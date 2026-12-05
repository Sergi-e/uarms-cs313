#pragma once
#include "../data/DatabaseGateway.h"
#include "AccessGuard.h"
#include "AuditLogger.h"
#include "SessionContext.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Globalization;
    using namespace MySql::Data::MySqlClient;

    // Draft, then Submitted by the lecturer, then Approved by the admin
    public ref class GradeService abstract sealed
    {
    private:
        // the database says whether a column points at login accounts or at people
        static int actorFor(MySqlConnection^ link, MySqlTransaction^ unit, String^ tableName, String^ columnName)
        {
            MySqlCommand^ command = gcnew MySqlCommand(
                "SELECT CAST(REFERENCED_TABLE_NAME AS CHAR) FROM information_schema.KEY_COLUMN_USAGE "
                "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = @tableName AND COLUMN_NAME = @columnName "
                "AND REFERENCED_TABLE_NAME IS NOT NULL LIMIT 1", link, unit);
            command->Parameters->AddWithValue("@tableName", tableName);
            command->Parameters->AddWithValue("@columnName", columnName);
            Object^ target = command->ExecuteScalar();
            if (target != nullptr && Convert::ToString(target) == "login_accounts")
                return SessionContext::AccountNo;
            return SessionContext::Holder->PersonNo;
        }

        // skipped when an AFTER trigger on grade_entries already keeps the history
        static void writeRevision(MySqlConnection^ link, MySqlTransaction^ unit, int entryNo,
            Object^ scoreBefore, double scoreAfter, Object^ stateBefore, String^ stateAfter)
        {
            MySqlCommand^ triggerCheck = gcnew MySqlCommand(
                "SELECT COUNT(*) FROM information_schema.TRIGGERS WHERE TRIGGER_SCHEMA = DATABASE() "
                "AND EVENT_OBJECT_TABLE = 'grade_entries' AND ACTION_TIMING = 'AFTER'", link, unit);
            if (Convert::ToInt32(triggerCheck->ExecuteScalar()) > 0)
                return;

            MySqlCommand^ command = gcnew MySqlCommand(
                "INSERT INTO grade_revisions (entry_no, score_before, score_after, state_before, state_after, "
                "changed_by, changed_at) VALUES (@entry, @scoreBefore, @scoreAfter, @stateBefore, @stateAfter, "
                "@actor, NOW())", link, unit);
            command->Parameters->AddWithValue("@entry", entryNo);
            command->Parameters->AddWithValue("@scoreBefore", scoreBefore);
            command->Parameters->AddWithValue("@scoreAfter", scoreAfter);
            command->Parameters->AddWithValue("@stateBefore", stateBefore);
            command->Parameters->AddWithValue("@stateAfter", stateAfter);
            command->Parameters->AddWithValue("@actor", actorFor(link, unit, "grade_revisions", "changed_by"));
            command->ExecuteNonQuery();
        }

        static bool refuse(MySqlTransaction^ unit, String^% notice, String^ message)
        {
            unit->Rollback();
            notice = message;
            return false;
        }

    public:
        // only the lecturer who teaches the section can score it, and only while it is a draft
        static bool saveScore(int registrationNo, String^ scoreText, String^% notice)
        {
            double score = 0;
            if (!Double::TryParse(scoreText->Trim(), NumberStyles::Float, CultureInfo::InvariantCulture, score)
                || score < 0 || score > 100)
            {
                notice = "Enter a score from 0 to 100.";
                return false;
            }

            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ lookup = gcnew MySqlCommand(
                        "SELECT s.lecturer_no, COALESCE(g.entry_no, 0) AS entry_no, g.raw_score, g.workflow_state "
                        "FROM course_registrations r JOIN course_sections s ON s.section_no = r.section_no "
                        "LEFT JOIN grade_entries g ON g.registration_no = r.registration_no "
                        "WHERE r.registration_no = @reg FOR UPDATE", link, unit);
                    lookup->Parameters->AddWithValue("@reg", registrationNo);

                    bool found = false;
                    int ownerNo = 0;
                    int entryNo = 0;
                    Object^ scoreBefore = DBNull::Value;
                    String^ stateText = String::Empty;
                    MySqlDataReader^ rows = lookup->ExecuteReader();
                    try
                    {
                        if (rows->Read())
                        {
                            found = true;
                            ownerNo = Convert::ToInt32(rows["lecturer_no"]);
                            entryNo = Convert::ToInt32(rows["entry_no"]);
                            stateText = DatabaseGateway::textFrom(rows["workflow_state"]);
                            if (!Convert::IsDBNull(rows["raw_score"]))
                                scoreBefore = Convert::ToDouble(rows["raw_score"]);
                        }
                    }
                    finally { rows->Close(); }

                    if (!found) return refuse(unit, notice, "That registration was not found.");
                    if (ownerNo != SessionContext::Holder->PersonNo)
                        return refuse(unit, notice, "You can only enter scores for your own sections.");
                    if (stateText == "Submitted" || stateText == "Approved")
                        return refuse(unit, notice, "This score is already submitted, so it is locked.");

                    int actorNo = actorFor(link, unit, "grade_entries", "last_changed_by");
                    Object^ stateBefore = DBNull::Value;
                    if (entryNo > 0)
                    {
                        stateBefore = stateText;
                        MySqlCommand^ change = gcnew MySqlCommand(
                            "UPDATE grade_entries SET raw_score = @score, last_changed_by = @actor, "
                            "last_changed_at = NOW() WHERE entry_no = @key", link, unit);
                        change->Parameters->AddWithValue("@score", score);
                        change->Parameters->AddWithValue("@actor", actorNo);
                        change->Parameters->AddWithValue("@key", entryNo);
                        change->ExecuteNonQuery();
                    }
                    else
                    {
                        MySqlCommand^ fresh = gcnew MySqlCommand(
                            "INSERT INTO grade_entries (registration_no, raw_score, workflow_state, entered_by, "
                            "last_changed_by, last_changed_at) VALUES (@reg, @score, 'Draft', @enteredBy, @actor, NOW())",
                            link, unit);
                        fresh->Parameters->AddWithValue("@reg", registrationNo);
                        fresh->Parameters->AddWithValue("@score", score);
                        fresh->Parameters->AddWithValue("@enteredBy", actorFor(link, unit, "grade_entries", "entered_by"));
                        fresh->Parameters->AddWithValue("@actor", actorNo);
                        fresh->ExecuteNonQuery();
                        entryNo = Convert::ToInt32(fresh->LastInsertedId);
                    }

                    writeRevision(link, unit, entryNo, scoreBefore, score, stateBefore, "Draft");
                    unit->Commit();
                    AuditLogger::log("GRADE_SAVE", "grade_entries", entryNo, "draft score saved");
                    notice = "Score saved as a draft.";
                    return true;
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }
        }

        static bool submitSection(int sectionNo, String^% notice)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ ownerLookup = gcnew MySqlCommand(
                        "SELECT lecturer_no FROM course_sections WHERE section_no = @section", link, unit);
                    ownerLookup->Parameters->AddWithValue("@section", sectionNo);
                    Object^ owner = ownerLookup->ExecuteScalar();
                    if (owner == nullptr || Convert::ToInt32(owner) != SessionContext::Holder->PersonNo)
                        return refuse(unit, notice, "You can only submit scores for your own sections.");

                    List<int>^ entries = gcnew List<int>();
                    List<double>^ scores = gcnew List<double>();
                    MySqlCommand^ draftLookup = gcnew MySqlCommand(
                        "SELECT g.entry_no, g.raw_score FROM grade_entries g "
                        "JOIN course_registrations r ON r.registration_no = g.registration_no "
                        "WHERE r.section_no = @section AND g.workflow_state = 'Draft' FOR UPDATE", link, unit);
                    draftLookup->Parameters->AddWithValue("@section", sectionNo);
                    MySqlDataReader^ rows = draftLookup->ExecuteReader();
                    try
                    {
                        while (rows->Read())
                        {
                            entries->Add(Convert::ToInt32(rows["entry_no"]));
                            scores->Add(Convert::ToDouble(rows["raw_score"]));
                        }
                    }
                    finally { rows->Close(); }

                    if (entries->Count == 0)
                        return refuse(unit, notice, "There are no draft scores to submit.");

                    int actorNo = actorFor(link, unit, "grade_entries", "last_changed_by");
                    for (int i = 0; i < entries->Count; i++)
                    {
                        MySqlCommand^ change = gcnew MySqlCommand(
                            "UPDATE grade_entries SET workflow_state = 'Submitted', last_changed_by = @actor, "
                            "last_changed_at = NOW() WHERE entry_no = @key AND workflow_state = 'Draft'", link, unit);
                        change->Parameters->AddWithValue("@actor", actorNo);
                        change->Parameters->AddWithValue("@key", entries[i]);
                        change->ExecuteNonQuery();
                        writeRevision(link, unit, entries[i], scores[i], scores[i], "Draft", "Submitted");
                    }

                    unit->Commit();
                    AuditLogger::log("GRADE_SUBMIT", "course_sections", sectionNo, Convert::ToString(entries->Count) + " scores");
                    notice = Convert::ToString(entries->Count) + " scores submitted for approval.";
                    return true;
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }
        }

        // admin only, and only entries that are still Submitted can be approved
        static bool approveEntries(List<int>^ entryNos, String^% notice)
        {
            AccessGuard::require("Admin");
            int approvedCount = 0;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    int approverNo = actorFor(link, unit, "grade_entries", "approved_by");
                    int changerNo = actorFor(link, unit, "grade_entries", "last_changed_by");
                    for each (int entryNo in entryNos)
                    {
                        MySqlCommand^ lookup = gcnew MySqlCommand(
                            "SELECT raw_score FROM grade_entries WHERE entry_no = @key "
                            "AND workflow_state = 'Submitted' FOR UPDATE", link, unit);
                        lookup->Parameters->AddWithValue("@key", entryNo);
                        Object^ found = lookup->ExecuteScalar();
                        if (found == nullptr) continue;
                        double score = Convert::ToDouble(found);

                        MySqlCommand^ change = gcnew MySqlCommand(
                            "UPDATE grade_entries SET workflow_state = 'Approved', approved_by = @approver, "
                            "last_changed_by = @changer, last_changed_at = NOW() WHERE entry_no = @key", link, unit);
                        change->Parameters->AddWithValue("@approver", approverNo);
                        change->Parameters->AddWithValue("@changer", changerNo);
                        change->Parameters->AddWithValue("@key", entryNo);
                        change->ExecuteNonQuery();
                        writeRevision(link, unit, entryNo, score, score, "Submitted", "Approved");
                        approvedCount++;
                    }
                    unit->Commit();
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }

            for each (int entryNo in entryNos)
                AuditLogger::log("GRADE_APPROVE", "grade_entries", entryNo, "approved");
            notice = Convert::ToString(approvedCount) + " scores approved.";
            return approvedCount > 0;
        }
    };
}
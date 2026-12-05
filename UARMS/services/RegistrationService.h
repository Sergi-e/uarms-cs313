#pragma once
#include "../data/DatabaseGateway.h"
#include "AuditLogger.h"

namespace UarmsCore {
    using namespace System;
    using namespace MySql::Data::MySqlClient;

    public ref class RegistrationService abstract sealed
    {
    private:
        static bool refuse(MySqlTransaction^ unit, String^% notice, String^ message)
        {
            unit->Rollback();
            notice = message;
            return false;
        }

    public:
        // Ashesi caps a term at 5.5 units
        literal double MaxUnitsPerTerm = 5.5;

        static bool enrol(int studentNo, int sectionNo, String^% notice)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    // FOR UPDATE locks the section so two students can't take the last seat together
                    MySqlCommand^ sectionLookup = gcnew MySqlCommand(
                        "SELECT s.term_no, s.seat_limit, c.credit_hours, t.term_open "
                        "FROM course_sections s JOIN courses c ON c.course_no = s.course_no "
                        "JOIN academic_terms t ON t.term_no = s.term_no "
                        "WHERE s.section_no = @section FOR UPDATE", link, unit);
                    sectionLookup->Parameters->AddWithValue("@section", sectionNo);

                    bool found = false;
                    bool termOpen = false;
                    int termNo = 0;
                    int seatLimit = 0;
                    double units = 0;
                    MySqlDataReader^ rows = sectionLookup->ExecuteReader();
                    try
                    {
                        if (rows->Read())
                        {
                            found = true;
                            termNo = Convert::ToInt32(rows["term_no"]);
                            seatLimit = Convert::ToInt32(rows["seat_limit"]);
                            units = Convert::ToDouble(rows["credit_hours"]);
                            termOpen = Convert::ToInt32(rows["term_open"]) == 1;
                        }
                    }
                    finally { rows->Close(); }

                    if (!found) return refuse(unit, notice, "That section no longer exists.");
                    if (!termOpen) return refuse(unit, notice, "Registration is closed for this term.");

                    // a dropped row is reused so the unique student and section pair stays valid
                    int existingNo = 0;
                    String^ existingStatus = String::Empty;
                    MySqlCommand^ existingLookup = gcnew MySqlCommand(
                        "SELECT registration_no, registration_status FROM course_registrations "
                        "WHERE student_no = @student AND section_no = @section", link, unit);
                    existingLookup->Parameters->AddWithValue("@student", studentNo);
                    existingLookup->Parameters->AddWithValue("@section", sectionNo);
                    rows = existingLookup->ExecuteReader();
                    try
                    {
                        if (rows->Read())
                        {
                            existingNo = Convert::ToInt32(rows["registration_no"]);
                            existingStatus = DatabaseGateway::textFrom(rows["registration_status"]);
                        }
                    }
                    finally { rows->Close(); }

                    if (existingStatus == "Registered")
                        return refuse(unit, notice, "You are already registered for this course.");

                    MySqlCommand^ seatCount = gcnew MySqlCommand(
                        "SELECT COUNT(*) FROM course_registrations WHERE section_no = @section "
                        "AND registration_status = 'Registered'", link, unit);
                    seatCount->Parameters->AddWithValue("@section", sectionNo);
                    if (Convert::ToInt32(seatCount->ExecuteScalar()) >= seatLimit)
                        return refuse(unit, notice, "This section is full.");

                    MySqlCommand^ loadCount = gcnew MySqlCommand(
                        "SELECT COALESCE(SUM(c.credit_hours), 0) FROM course_registrations r "
                        "JOIN course_sections x ON x.section_no = r.section_no "
                        "JOIN courses c ON c.course_no = x.course_no "
                        "WHERE r.student_no = @student AND x.term_no = @term AND r.registration_status = 'Registered'",
                        link, unit);
                    loadCount->Parameters->AddWithValue("@student", studentNo);
                    loadCount->Parameters->AddWithValue("@term", termNo);
                    double currentLoad = Convert::ToDouble(loadCount->ExecuteScalar());
                    if (currentLoad + units > MaxUnitsPerTerm)
                        return refuse(unit, notice, "That would take you over " + MaxUnitsPerTerm + " units for this term.");

                    int registrationNo = existingNo;
                    if (existingNo > 0)
                    {
                        MySqlCommand^ reuse = gcnew MySqlCommand(
                            "UPDATE course_registrations SET registration_status = 'Registered', registered_on = NOW() "
                            "WHERE registration_no = @key", link, unit);
                        reuse->Parameters->AddWithValue("@key", existingNo);
                        reuse->ExecuteNonQuery();
                    }
                    else
                    {
                        MySqlCommand^ fresh = gcnew MySqlCommand(
                            "INSERT INTO course_registrations (student_no, section_no, registered_on, registration_status) "
                            "VALUES (@student, @section, NOW(), 'Registered')", link, unit);
                        fresh->Parameters->AddWithValue("@student", studentNo);
                        fresh->Parameters->AddWithValue("@section", sectionNo);
                        fresh->ExecuteNonQuery();
                        registrationNo = Convert::ToInt32(fresh->LastInsertedId);
                    }

                    unit->Commit();
                    AuditLogger::log("REGISTER", "course_registrations", registrationNo, "section " + sectionNo);
                    notice = "You are registered.";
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

        // a course with a grade on it can't be dropped any more
        static bool withdraw(int studentNo, int registrationNo, String^% notice)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ check = gcnew MySqlCommand(
                    "SELECT r.registration_status, t.term_open, "
                    "(SELECT COUNT(*) FROM grade_entries g WHERE g.registration_no = r.registration_no) AS grades_held "
                    "FROM course_registrations r "
                    "JOIN course_sections s ON s.section_no = r.section_no "
                    "JOIN academic_terms t ON t.term_no = s.term_no "
                    "WHERE r.registration_no = @key AND r.student_no = @student", link);
                check->Parameters->AddWithValue("@key", registrationNo);
                check->Parameters->AddWithValue("@student", studentNo);

                bool found = false;
                bool termOpen = false;
                int gradesHeld = 0;
                String^ statusText = String::Empty;
                MySqlDataReader^ rows = check->ExecuteReader();
                try
                {
                    if (rows->Read())
                    {
                        found = true;
                        statusText = DatabaseGateway::textFrom(rows["registration_status"]);
                        termOpen = Convert::ToInt32(rows["term_open"]) == 1;
                        gradesHeld = Convert::ToInt32(rows["grades_held"]);
                    }
                }
                finally { rows->Close(); }

                if (!found) { notice = "That registration was not found."; return false; }
                if (statusText != "Registered") { notice = "That course is already dropped."; return false; }
                if (!termOpen) { notice = "Registration is closed for this term, so the course can't be dropped."; return false; }
                if (gradesHeld > 0) { notice = "This course already has a grade, so it can't be dropped."; return false; }

                MySqlCommand^ drop = gcnew MySqlCommand(
                    "UPDATE course_registrations SET registration_status = 'Dropped' WHERE registration_no = @key", link);
                drop->Parameters->AddWithValue("@key", registrationNo);
                drop->ExecuteNonQuery();
                AuditLogger::log("DROP", "course_registrations", registrationNo, "dropped by student");
                notice = "Course dropped.";
                return true;
            }
            finally { link->Close(); }
        }
    };
}
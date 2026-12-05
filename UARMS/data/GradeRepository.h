#pragma once
#include "DatabaseGateway.h"
#include "../entities/GradeLine.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class GradeRepository abstract sealed
    {
    private:
        // LEFT JOIN so students with no score yet still show up as "Not entered"
        literal String^ LineSelect =
            L"SELECT r.registration_no, COALESCE(g.entry_no, 0) AS entry_no, st.index_number, "
            L"CONCAT(p.surname, ', ', p.given_name) AS student_name, c.course_code, "
            L"CONCAT(t.academic_year, ' ', t.term_label) AS term_name, "
            L"COALESCE(CAST(g.raw_score AS CHAR), '') AS score_text, "
            L"COALESCE(g.letter_awarded, '') AS letter_text, "
            L"COALESCE(g.workflow_state, 'Not entered') AS state_text "
            L"FROM course_registrations r "
            L"JOIN students st ON st.person_no = r.student_no "
            L"JOIN people p ON p.person_no = r.student_no "
            L"JOIN course_sections s ON s.section_no = r.section_no "
            L"JOIN courses c ON c.course_no = s.course_no "
            L"JOIN academic_terms t ON t.term_no = s.term_no "
            L"LEFT JOIN grade_entries g ON g.registration_no = r.registration_no ";

        static List<GradeLine^>^ loadLines(MySqlCommand^ command)
        {
            List<GradeLine^>^ lines = gcnew List<GradeLine^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                {
                    GradeLine^ line = gcnew GradeLine();
                    line->RegistrationNo = Convert::ToInt32(rows["registration_no"]);
                    line->EntryNo = Convert::ToInt32(rows["entry_no"]);
                    line->IndexNumber = DatabaseGateway::textFrom(rows["index_number"]);
                    line->StudentName = DatabaseGateway::textFrom(rows["student_name"]);
                    line->CourseCode = DatabaseGateway::textFrom(rows["course_code"]);
                    line->TermName = DatabaseGateway::textFrom(rows["term_name"]);
                    line->ScoreText = DatabaseGateway::textFrom(rows["score_text"]);
                    line->LetterText = DatabaseGateway::textFrom(rows["letter_text"]);
                    line->StateText = DatabaseGateway::textFrom(rows["state_text"]);
                    lines->Add(line);
                }
            }
            finally { rows->Close(); }
            return lines;
        }

    public:
        static List<GradeLine^>^ fetchSectionGrades(int sectionNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    LineSelect + "WHERE r.section_no = @section AND r.registration_status = 'Registered' "
                    "ORDER BY p.surname, p.given_name", link);
                command->Parameters->AddWithValue("@section", sectionNo);
                return loadLines(command);
            }
            finally { link->Close(); }
        }

        static List<GradeLine^>^ fetchSubmitted()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    LineSelect + "WHERE g.workflow_state = 'Submitted' ORDER BY c.course_code, p.surname", link);
                return loadLines(command);
            }
            finally { link->Close(); }
        }
    };
}
#pragma once
#include "DatabaseGateway.h"
#include "../entities/RegistrationLine.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class RegistrationRepository abstract sealed
    {
    private:
        literal String^ JoinedTables =
            L"FROM course_sections s "
            L"JOIN courses c ON c.course_no = s.course_no "
            L"JOIN academic_terms t ON t.term_no = s.term_no "
            L"JOIN people p ON p.person_no = s.lecturer_no ";

        static RegistrationLine^ readLine(MySqlDataReader^ rows)
        {
            RegistrationLine^ line = gcnew RegistrationLine();
            line->Key = Convert::ToInt32(rows["line_key"]);
            line->CourseCode = DatabaseGateway::textFrom(rows["course_code"]);
            line->CourseTitle = DatabaseGateway::textFrom(rows["course_title"]);
            line->TermName = DatabaseGateway::textFrom(rows["term_name"]);
            line->LecturerName = DatabaseGateway::textFrom(rows["lecturer_name"]);
            line->Units = Convert::ToDouble(rows["credit_hours"]);
            line->SeatsLeft = Convert::ToInt32(rows["seats_left"]);
            line->Status = DatabaseGateway::textFrom(rows["status_text"]);
            return line;
        }

        static List<RegistrationLine^>^ loadLines(MySqlCommand^ command)
        {
            List<RegistrationLine^>^ lines = gcnew List<RegistrationLine^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    lines->Add(readLine(rows));
            }
            finally { rows->Close(); }
            return lines;
        }

    public:
        // sections in open terms that this student has not already taken
        static List<RegistrationLine^>^ fetchOpenOfferings(int studentNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT s.section_no AS line_key, c.course_code, c.course_title, "
                    "CONCAT(t.academic_year, ' ', t.term_label) AS term_name, "
                    "CONCAT(p.given_name, ' ', p.surname) AS lecturer_name, c.credit_hours, "
                    "s.seat_limit - (SELECT COUNT(*) FROM course_registrations r WHERE r.section_no = s.section_no "
                    "AND r.registration_status = 'Registered') AS seats_left, 'Open' AS status_text "
                    + JoinedTables +
                    "WHERE t.term_open = 1 AND c.archived_on IS NULL AND NOT EXISTS "
                    "(SELECT 1 FROM course_registrations m WHERE m.student_no = @student "
                    "AND m.section_no = s.section_no AND m.registration_status = 'Registered') "
                    "ORDER BY c.course_code", link);
                command->Parameters->AddWithValue("@student", studentNo);
                return loadLines(command);
            }
            finally { link->Close(); }
        }

        static List<RegistrationLine^>^ fetchMyRegistrations(int studentNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT r.registration_no AS line_key, c.course_code, c.course_title, "
                    "CONCAT(t.academic_year, ' ', t.term_label) AS term_name, "
                    "CONCAT(p.given_name, ' ', p.surname) AS lecturer_name, c.credit_hours, "
                    "0 AS seats_left, r.registration_status AS status_text "
                    "FROM course_registrations r "
                    "JOIN course_sections s ON s.section_no = r.section_no "
                    "JOIN courses c ON c.course_no = s.course_no "
                    "JOIN academic_terms t ON t.term_no = s.term_no "
                    "JOIN people p ON p.person_no = s.lecturer_no "
                    "WHERE r.student_no = @student "
                    "ORDER BY t.academic_year DESC, t.term_label, c.course_code", link);
                command->Parameters->AddWithValue("@student", studentNo);
                return loadLines(command);
            }
            finally { link->Close(); }
        }
    };
}
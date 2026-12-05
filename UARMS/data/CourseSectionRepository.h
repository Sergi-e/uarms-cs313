#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/CourseSection.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class CourseSectionRepository : public IRepository<CourseSection^>
    {
    private:
        // lecturers share their person_no with people, so the name comes from there
        literal String^ SelectColumns =
            L"SELECT s.section_no, s.course_no, c.course_code, c.course_title, s.term_no, "
            L"t.academic_year, t.term_label, s.lecturer_no, "
            L"CONCAT(p.given_name, ' ', p.surname) AS lecturer_name, s.seat_limit "
            L"FROM course_sections s "
            L"JOIN courses c ON c.course_no = s.course_no "
            L"JOIN academic_terms t ON t.term_no = s.term_no "
            L"JOIN people p ON p.person_no = s.lecturer_no";

        literal String^ SectionOrder = L" ORDER BY t.academic_year DESC, t.term_label, c.course_code";

        static CourseSection^ readSection(MySqlDataReader^ rows)
        {
            CourseSection^ offering = gcnew CourseSection();
            offering->SectionNo = Convert::ToInt32(rows["section_no"]);
            offering->CourseNo = Convert::ToInt32(rows["course_no"]);
            offering->CourseCode = DatabaseGateway::textFrom(rows["course_code"]);
            offering->CourseTitle = DatabaseGateway::textFrom(rows["course_title"]);
            offering->TermNo = Convert::ToInt32(rows["term_no"]);
            offering->AcademicYear = DatabaseGateway::textFrom(rows["academic_year"]);
            offering->TermLabel = DatabaseGateway::textFrom(rows["term_label"]);
            offering->LecturerNo = Convert::ToInt32(rows["lecturer_no"]);
            offering->LecturerName = DatabaseGateway::textFrom(rows["lecturer_name"]);
            offering->SeatLimit = Convert::ToInt32(rows["seat_limit"]);
            return offering;
        }

        static List<CourseSection^>^ loadList(MySqlCommand^ command)
        {
            List<CourseSection^>^ found = gcnew List<CourseSection^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readSection(rows));
            }
            finally { rows->Close(); }
            return found;
        }

    public:
        virtual List<CourseSection^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + SectionOrder, link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<CourseSection^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + SectionOrder + " LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        // the lecturer's own "My Sections" screen will use this
        List<CourseSection^>^ fetchByLecturer(int lecturerNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE s.lecturer_no = @lecturer" + SectionOrder, link);
                command->Parameters->AddWithValue("@lecturer", lecturerNo);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual int countAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM course_sections", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual CourseSection^ fetchById(int key)
        {
            CourseSection^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE s.section_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readSection(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        virtual int insert(CourseSection^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO course_sections (course_no, term_no, lecturer_no, seat_limit) "
                    "VALUES (@course, @term, @lecturer, @seats)", link);
                command->Parameters->AddWithValue("@course", item->CourseNo);
                command->Parameters->AddWithValue("@term", item->TermNo);
                command->Parameters->AddWithValue("@lecturer", item->LecturerNo);
                command->Parameters->AddWithValue("@seats", item->SeatLimit);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(CourseSection^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE course_sections SET course_no = @course, term_no = @term, lecturer_no = @lecturer, "
                    "seat_limit = @seats WHERE section_no = @key", link);
                command->Parameters->AddWithValue("@course", item->CourseNo);
                command->Parameters->AddWithValue("@term", item->TermNo);
                command->Parameters->AddWithValue("@lecturer", item->LecturerNo);
                command->Parameters->AddWithValue("@seats", item->SeatLimit);
                command->Parameters->AddWithValue("@key", item->SectionNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        // a real delete, the database refuses it once students are registered
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("DELETE FROM course_sections WHERE section_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}
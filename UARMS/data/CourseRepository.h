#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/Course.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class CourseRepository : public IRepository<Course^>
    {
    private:
        // joined to programmes so the grid can show the programme name
        literal String^ SelectColumns =
            L"SELECT c.course_no, c.programme_no, p.programme_name, c.course_code, c.course_title, "
            L"c.credit_hours, c.study_level, c.archived_on "
            L"FROM courses c JOIN programmes p ON p.programme_no = c.programme_no";

        static Course^ readCourse(MySqlDataReader^ rows)
        {
            Course^ subject = gcnew Course();
            subject->CourseNo = Convert::ToInt32(rows["course_no"]);
            subject->ProgrammeNo = Convert::ToInt32(rows["programme_no"]);
            subject->ProgrammeName = DatabaseGateway::textFrom(rows["programme_name"]);
            subject->CourseCode = DatabaseGateway::textFrom(rows["course_code"]);
            subject->CourseTitle = DatabaseGateway::textFrom(rows["course_title"]);
            subject->CreditHours = Convert::ToDouble(rows["credit_hours"]);
            subject->StudyLevel = Convert::ToInt32(rows["study_level"]);
            subject->ArchivedOn = DatabaseGateway::dateFrom(rows["archived_on"]);
            return subject;
        }

        static List<Course^>^ loadList(MySqlCommand^ command)
        {
            List<Course^>^ found = gcnew List<Course^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readCourse(rows));
            }
            finally { rows->Close(); }
            return found;
        }

    public:
        virtual List<Course^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE c.archived_on IS NULL ORDER BY c.course_code", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<Course^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE c.archived_on IS NULL ORDER BY c.course_code LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        // course registration will use this to list one programme's courses
        List<Course^>^ fetchByProgramme(int programmeNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE c.archived_on IS NULL AND c.programme_no = @programme ORDER BY c.course_code", link);
                command->Parameters->AddWithValue("@programme", programmeNo);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual int countAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT COUNT(*) FROM courses WHERE archived_on IS NULL", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Course^ fetchById(int key)
        {
            Course^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE c.course_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readCourse(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        virtual int insert(Course^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO courses (programme_no, course_code, course_title, credit_hours, study_level) "
                    "VALUES (@programme, @code, @title, @units, @level)", link);
                command->Parameters->AddWithValue("@programme", item->ProgrammeNo);
                command->Parameters->AddWithValue("@code", item->CourseCode);
                command->Parameters->AddWithValue("@title", item->CourseTitle);
                command->Parameters->AddWithValue("@units", item->CreditHours);
                command->Parameters->AddWithValue("@level", item->StudyLevel);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(Course^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE courses SET programme_no = @programme, course_code = @code, course_title = @title, "
                    "credit_hours = @units, study_level = @level WHERE course_no = @key", link);
                command->Parameters->AddWithValue("@programme", item->ProgrammeNo);
                command->Parameters->AddWithValue("@code", item->CourseCode);
                command->Parameters->AddWithValue("@title", item->CourseTitle);
                command->Parameters->AddWithValue("@units", item->CreditHours);
                command->Parameters->AddWithValue("@level", item->StudyLevel);
                command->Parameters->AddWithValue("@key", item->CourseNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        // archive, not delete: sections and past grades still point at the course
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE courses SET archived_on = CURDATE() WHERE course_no = @key AND archived_on IS NULL", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}
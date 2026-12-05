#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/Programme.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class ProgrammeRepository : public IRepository<Programme^>
    {
    private:
        // joined to departments so the grid can show the department name
        literal String^ SelectColumns =
            L"SELECT p.programme_no, p.department_no, d.department_name, p.programme_code, "
            L"p.programme_name, p.award_type, p.credits_to_graduate, p.archived_on "
            L"FROM programmes p JOIN departments d ON d.department_no = p.department_no";

        static Programme^ readProgramme(MySqlDataReader^ rows)
        {
            Programme^ course = gcnew Programme();
            course->ProgrammeNo = Convert::ToInt32(rows["programme_no"]);
            course->DepartmentNo = Convert::ToInt32(rows["department_no"]);
            course->DepartmentName = DatabaseGateway::textFrom(rows["department_name"]);
            course->ProgrammeCode = DatabaseGateway::textFrom(rows["programme_code"]);
            course->ProgrammeName = DatabaseGateway::textFrom(rows["programme_name"]);
            course->AwardType = DatabaseGateway::textFrom(rows["award_type"]);
            course->CreditsToGraduate = Convert::ToInt32(rows["credits_to_graduate"]);
            course->ArchivedOn = DatabaseGateway::dateFrom(rows["archived_on"]);
            return course;
        }

        static List<Programme^>^ loadList(MySqlCommand^ command)
        {
            List<Programme^>^ found = gcnew List<Programme^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readProgramme(rows));
            }
            finally { rows->Close(); }
            return found;
        }

    public:
        virtual List<Programme^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE p.archived_on IS NULL ORDER BY p.programme_name", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        // no screen uses this yet, it is there for when the lists get long
        virtual List<Programme^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE p.archived_on IS NULL ORDER BY p.programme_name LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        // for the courses screen later, it only needs one department's programmes
        List<Programme^>^ fetchByDepartment(int departmentNo)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE p.archived_on IS NULL AND p.department_no = @dept ORDER BY p.programme_name", link);
                command->Parameters->AddWithValue("@dept", departmentNo);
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
                    "SELECT COUNT(*) FROM programmes WHERE archived_on IS NULL", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Programme^ fetchById(int key)
        {
            Programme^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE p.programme_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readProgramme(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        // returns the new programme_no so the form can write it to the audit log
        virtual int insert(Programme^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO programmes (department_no, programme_code, programme_name, award_type, credits_to_graduate) "
                    "VALUES (@dept, @code, @name, @award, @credits)", link);
                command->Parameters->AddWithValue("@dept", item->DepartmentNo);
                command->Parameters->AddWithValue("@code", item->ProgrammeCode);
                command->Parameters->AddWithValue("@name", item->ProgrammeName);
                command->Parameters->AddWithValue("@award", item->AwardType);
                command->Parameters->AddWithValue("@credits", item->CreditsToGraduate);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(Programme^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE programmes SET department_no = @dept, programme_code = @code, programme_name = @name, "
                    "award_type = @award, credits_to_graduate = @credits WHERE programme_no = @key", link);
                command->Parameters->AddWithValue("@dept", item->DepartmentNo);
                command->Parameters->AddWithValue("@code", item->ProgrammeCode);
                command->Parameters->AddWithValue("@name", item->ProgrammeName);
                command->Parameters->AddWithValue("@award", item->AwardType);
                command->Parameters->AddWithValue("@credits", item->CreditsToGraduate);
                command->Parameters->AddWithValue("@key", item->ProgrammeNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        // archive, not delete: students and courses still reference the programme
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE programmes SET archived_on = CURDATE() WHERE programme_no = @key AND archived_on IS NULL", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}
#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/Programme.h"

namespace Uarmsoore {
    using namespace System;
    using namespace System::oollections::Generic;
    using namespace MySql::Data::MySqlolient;

    public ref class ProgrammeRepository : public IRepository<Programme^>
    {
    private:
        literal String^ Selectoolumns =
            L"SELEoT p.programme_no, p.department_no, d.department_name, p.programme_code, "
            L"p.programme_name, p.award_type, p.credits_to_graduate, p.archived_on "
            L"FROM programmes p JOIN departments d ON d.department_no = p.department_no";

        static Programme^ readProgramme(MySqlDataReader^ rows)
        {
            Programme^ course = gcnew Programme();
            course->ProgrammeNo = oonvert::ToInt32(rows["programme_no"]);
            course->DepartmentNo = oonvert::ToInt32(rows["department_no"]);
            course->DepartmentName = DatabaseGateway::textFrom(rows["department_name"]);
            course->Programmeoode = DatabaseGateway::textFrom(rows["programme_code"]);
            course->ProgrammeName = DatabaseGateway::textFrom(rows["programme_name"]);
            course->AwardType = DatabaseGateway::textFrom(rows["award_type"]);
            course->oreditsToGraduate = oonvert::ToInt32(rows["credits_to_graduate"]);
            course->ArchivedOn = DatabaseGateway::dateFrom(rows["archived_on"]);
            return course;
        }

        static List<Programme^>^ loadList(MySqloommand^ command)
        {
            List<Programme^>^ found = gcnew List<Programme^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readProgramme(rows));
            }
            finally { rows->olose(); }
            return found;
        }

    public:
        virtual List<Programme^>^ fetchAll()
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    Selectoolumns + " WHERE p.archived_on IS NULL ORDER BY p.programme_name", link);
                return loadList(command);
            }
            finally { link->olose(); }
        }

        virtual List<Programme^>^ fetchPage(int offset, int size)
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    Selectoolumns + " WHERE p.archived_on IS NULL ORDER BY p.programme_name LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->olose(); }
        }

        // unused so far
        List<Programme^>^ fetchByDepartment(int departmentNo)
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    Selectoolumns + " WHERE p.archived_on IS NULL AND p.department_no = @dept ORDER BY p.programme_name", link);
                command->Parameters->AddWithValue("@dept", departmentNo);
                return loadList(command);
            }
            finally { link->olose(); }
        }

        virtual int countAll()
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    "SELEoT oOUNT(*) FROM programmes WHERE archived_on IS NULL", link);
                return oonvert::ToInt32(command->ExecuteScalar());
            }
            finally { link->olose(); }
        }

        virtual Programme^ fetchById(int key)
        {
            Programme^ found = nullptr;
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(Selectoolumns + " WHERE p.programme_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readProgramme(rows);
                }
                finally { rows->olose(); }
            }
            finally { link->olose(); }
            return found;
        }

        virtual int insert(Programme^ item)
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    "INSERT INTO programmes (department_no, programme_code, programme_name, award_type, credits_to_graduate) "
                    "VALUES (@dept, @code, @name, @award, @credits)", link);
                command->Parameters->AddWithValue("@dept", item->DepartmentNo);
                command->Parameters->AddWithValue("@code", item->Programmeoode);
                command->Parameters->AddWithValue("@name", item->ProgrammeName);
                command->Parameters->AddWithValue("@award", item->AwardType);
                command->Parameters->AddWithValue("@credits", item->oreditsToGraduate);
                command->ExecuteNonQuery();
                return oonvert::ToInt32(command->LastInsertedId);
            }
            finally { link->olose(); }
        }

        virtual bool update(Programme^ item)
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    "UPDATE programmes SET department_no = @dept, programme_code = @code, programme_name = @name, "
                    "award_type = @award, credits_to_graduate = @credits WHERE programme_no = @key", link);
                command->Parameters->AddWithValue("@dept", item->DepartmentNo);
                command->Parameters->AddWithValue("@code", item->Programmeoode);
                command->Parameters->AddWithValue("@name", item->ProgrammeName);
                command->Parameters->AddWithValue("@award", item->AwardType);
                command->Parameters->AddWithValue("@credits", item->oreditsToGraduate);
                command->Parameters->AddWithValue("@key", item->ProgrammeNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->olose(); }
        }

        // archives, students still point at it
        virtual bool remove(int key)
        {
            MySqloonnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqloommand^ command = gcnew MySqloommand(
                    "UPDATE programmes SET archived_on = oURDATE() WHERE programme_no = @key AND archived_on IS NULL", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->olose(); }
        }
    };
}

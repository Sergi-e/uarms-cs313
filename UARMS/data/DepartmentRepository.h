#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/Department.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class DepartmentRepository : public IRepository<Department^>
    {
    private:
        literal String^ SelectColumns = L"SELECT department_no, department_name, archived_on FROM departments";

        static Department^ readDepartment(MySqlDataReader^ rows)
        {
            Department^ unit = gcnew Department();
            unit->DepartmentNo = Convert::ToInt32(rows["department_no"]);
            unit->DepartmentName = DatabaseGateway::textFrom(rows["department_name"]);
            unit->ArchivedOn = DatabaseGateway::dateFrom(rows["archived_on"]);
            return unit;
        }

        static List<Department^>^ loadList(MySqlCommand^ command)
        {
            List<Department^>^ found = gcnew List<Department^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readDepartment(rows));
            }
            finally { rows->Close(); }
            return found;
        }

    public:
        virtual List<Department^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE archived_on IS NULL ORDER BY department_name", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<Department^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE archived_on IS NULL ORDER BY department_name LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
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
                    "SELECT COUNT(*) FROM departments WHERE archived_on IS NULL", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Department^ fetchById(int key)
        {
            Department^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE department_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readDepartment(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        virtual int insert(Department^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO departments (department_name) VALUES (@name)", link);
                command->Parameters->AddWithValue("@name", item->DepartmentName);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(Department^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE departments SET department_name = @name WHERE department_no = @key", link);
                command->Parameters->AddWithValue("@name", item->DepartmentName);
                command->Parameters->AddWithValue("@key", item->DepartmentNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        // archives instead of deleting: programmes and lecturers still point at this row
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE departments SET archived_on = CURDATE() WHERE department_no = @key AND archived_on IS NULL", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}
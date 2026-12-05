#pragma once
#using <System.Data.dll>
#include "DatabaseGateway.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Data;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    // the report views are read as plain tables, so the grid shows whatever columns a view has
    public ref class ReportRepository abstract sealed
    {
    private:
        static DataTable^ readTable(MySqlCommand^ command)
        {
            DataTable^ table = gcnew DataTable();
            MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(command);
            adapter->Fill(table);
            return table;
        }

        // a view may name the student by index number or by person number
        static String^ findStudentColumn(MySqlConnection^ link, String^ viewName)
        {
            List<String^>^ present = gcnew List<String^>();
            MySqlCommand^ command = gcnew MySqlCommand(
                "SELECT CAST(COLUMN_NAME AS CHAR) FROM information_schema.COLUMNS "
                "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = @view", link);
            command->Parameters->AddWithValue("@view", viewName);
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    present->Add(Convert::ToString(rows[0]));
            }
            finally { rows->Close(); }

            array<String^>^ wanted = gcnew array<String^>{ "index_number", "student_no", "person_no" };
            for each (String^ name in wanted)
            {
                if (present->Contains(name))
                    return name;
            }
            return nullptr;
        }

    public:
        static DataTable^ forStudent(String^ viewName, int personNo, String^ indexNumber)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                String^ column = findStudentColumn(link, viewName);
                if (column == nullptr)
                    throw gcnew InvalidOperationException("The view " + viewName + " has no column that names the student.");
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT * FROM " + viewName + " WHERE " + column + " = @who", link);
                if (column == "index_number")
                    command->Parameters->AddWithValue("@who", indexNumber);
                else
                    command->Parameters->AddWithValue("@who", personNo);
                return readTable(command);
            }
            finally { link->Close(); }
        }

        static DataTable^ graduationList()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("SELECT * FROM v_graduation_candidates", link);
                return readTable(command);
            }
            finally { link->Close(); }
        }
    };
}
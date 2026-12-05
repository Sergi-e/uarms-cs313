#pragma once
#include "../data/DatabaseGateway.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class ColumnChoices abstract sealed
    {
    public:
        // turns enum('Active','Deferred') into a list of the words inside
        static List<String^>^ forColumn(String^ tableName, String^ columnName)
        {
            List<String^>^ options = gcnew List<String^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT CAST(COLUMN_TYPE AS CHAR) FROM information_schema.COLUMNS "
                    "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = @tableName AND COLUMN_NAME = @columnName", link);
                command->Parameters->AddWithValue("@tableName", tableName);
                command->Parameters->AddWithValue("@columnName", columnName);
                Object^ answer = command->ExecuteScalar();
                if (answer == nullptr) return options;

                String^ typeText = Convert::ToString(answer);
                int open = typeText->IndexOf('(');
                int close = typeText->LastIndexOf(')');
                if (open < 0 || close < open) return options;

                String^ inside = typeText->Substring(open + 1, close - open - 1);
                for each (String^ piece in inside->Split(gcnew array<wchar_t>{ ',' }))
                    options->Add(piece->Trim()->Trim(gcnew array<wchar_t>{ '\'' }));
            }
            finally { link->Close(); }
            return options;
        }
    };
}
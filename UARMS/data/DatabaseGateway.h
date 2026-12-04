#pragma once
#using <System.dll>
#using <System.Data.dll>

namespace UarmsCore {
    using namespace System;
    using namespace System::Data;
    using namespace MySql::Data::MySqlClient;

    // One place for the connection text and the small helpers every repository needs.
    public ref class DatabaseGateway abstract sealed
    {
    public:
        literal String^ ConnectionText =
            L"datasource=localhost;port=3306;username=root;password=;database=uarms;";

        static MySqlConnection^ openLink()
        {
            MySqlConnection^ link = gcnew MySqlConnection(ConnectionText);
            link->Open();
            return link;
        }

        static String^ textFrom(Object^ cell)
        {
            return Convert::IsDBNull(cell) ? String::Empty : cell->ToString();
        }

        static DateTime dateFrom(Object^ cell)
        {
            return Convert::IsDBNull(cell) ? DateTime::MinValue : Convert::ToDateTime(cell);
        }
    };
}
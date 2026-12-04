#pragma once
#include "PersonRowMapper.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class StudentRepository abstract sealed
    {
    public:
        static List<Student^>^ fetchAllStudents()
        {
            List<Student^>^ roster = gcnew List<Student^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StudentSelect + " ORDER BY p.surname, p.given_name", link);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        roster->Add(PersonRowMapper::readStudent(rows));
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return roster;
        }

        static Student^ fetchStudent(int personNo)
        {
            Student^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StudentSelect + " WHERE p.person_no = @personNo", link);
                lookup->Parameters->AddWithValue("@personNo", personNo);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = PersonRowMapper::readStudent(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }
    };
}
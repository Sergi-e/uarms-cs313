#pragma once
#include "PersonRowMapper.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class LecturerRepository abstract sealed
    {
    public:
        static List<Lecturer^>^ fetchAllLecturers()
        {
            List<Lecturer^>^ teachingStaff = gcnew List<Lecturer^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::LecturerSelect + " ORDER BY p.surname, p.given_name", link);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        teachingStaff->Add(PersonRowMapper::readLecturer(rows));
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return teachingStaff;
        }

        static Lecturer^ fetchLecturer(int personNo)
        {
            Lecturer^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::LecturerSelect + " WHERE p.person_no = @personNo", link);
                lookup->Parameters->AddWithValue("@personNo", personNo);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = PersonRowMapper::readLecturer(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }
    };
}
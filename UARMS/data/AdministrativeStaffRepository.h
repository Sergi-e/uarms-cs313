#pragma once
#include "PersonRowMapper.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class AdministrativeStaffRepository abstract sealed
    {
    public:
        static List<AdministrativeStaff^>^ fetchAllStaff()
        {
            List<AdministrativeStaff^>^ registryTeam = gcnew List<AdministrativeStaff^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StaffSelect + " ORDER BY p.surname, p.given_name", link);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        registryTeam->Add(PersonRowMapper::readStaffMember(rows));
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return registryTeam;
        }

        static AdministrativeStaff^ fetchStaffMember(int personNo)
        {
            AdministrativeStaff^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StaffSelect + " WHERE p.person_no = @personNo", link);
                lookup->Parameters->AddWithValue("@personNo", personNo);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = PersonRowMapper::readStaffMember(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }
    };
}
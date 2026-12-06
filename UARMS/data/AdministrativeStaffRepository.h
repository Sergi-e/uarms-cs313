#pragma once
#include "IRepository.h"
#include "PersonRowMapper.h"
#include "PersonWriter.h"
#include "../entities/AdministrativeStaffLine.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class AdministrativeStaffRepository : public IRepository<AdministrativeStaff^>
    {
    private:
        static void addStaffValues(MySqlCommand^ command, AdministrativeStaff^ item)
        {
            command->Parameters->AddWithValue("@jobTitle", PersonWriter::textOrNull(item->JobTitle));
            command->Parameters->AddWithValue("@hired", item->HiredOn);
        }

        // codes look like AS-201: one more than the highest number already used
        static String^ issueStaffCode(MySqlConnection^ link, MySqlTransaction^ unit)
        {
            MySqlCommand^ command = gcnew MySqlCommand(
                "SELECT COALESCE(MAX(CAST(SUBSTRING(staff_code, 4) AS UNSIGNED)), 0) + 1 FROM administrative_staff",
                link, unit);
            int next = Convert::ToInt32(command->ExecuteScalar());
            return String::Format("AS-{0:000}", next);
        }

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

        // the screen shows this list, capped at 200 rows so a big school stays fast
        static List<AdministrativeStaffLine^>^ fetchRoster(String^ filter)
        {
            List<AdministrativeStaffLine^>^ lines = gcnew List<AdministrativeStaffLine^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                String^ sqlText =
                    "SELECT a.person_no, a.staff_code, CONCAT(p.surname, ', ', p.given_name) AS full_name, a.job_title "
                    "FROM administrative_staff a JOIN people p ON p.person_no = a.person_no ";
                bool searching = !String::IsNullOrWhiteSpace(filter);
                if (searching)
                    sqlText += "WHERE a.staff_code LIKE @filter OR p.surname LIKE @filter OR p.given_name LIKE @filter ";
                sqlText += "ORDER BY p.surname, p.given_name LIMIT 200";

                MySqlCommand^ command = gcnew MySqlCommand(sqlText, link);
                if (searching)
                    command->Parameters->AddWithValue("@filter", "%" + filter->Trim() + "%");

                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    while (rows->Read())
                    {
                        AdministrativeStaffLine^ line = gcnew AdministrativeStaffLine();
                        line->PersonNo = Convert::ToInt32(rows["person_no"]);
                        line->StaffCode = DatabaseGateway::textFrom(rows["staff_code"]);
                        line->FullName = DatabaseGateway::textFrom(rows["full_name"]);
                        line->JobTitle = DatabaseGateway::textFrom(rows["job_title"]);
                        lines->Add(line);
                    }
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return lines;
        }

        virtual List<AdministrativeStaff^>^ fetchAll() { return fetchAllStaff(); }

        virtual List<AdministrativeStaff^>^ fetchPage(int offset, int size)
        {
            List<AdministrativeStaff^>^ page = gcnew List<AdministrativeStaff^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StaffSelect + " ORDER BY p.surname, p.given_name LIMIT @size OFFSET @offset", link);
                lookup->Parameters->AddWithValue("@size", size);
                lookup->Parameters->AddWithValue("@offset", offset);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        page->Add(PersonRowMapper::readStaffMember(rows));
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return page;
        }

        virtual int countAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM administrative_staff", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual AdministrativeStaff^ fetchById(int key) { return fetchStaffMember(key); }

        virtual int insert(AdministrativeStaff^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    int newNo = PersonWriter::insertPerson(link, unit, item);
                    String^ issued = issueStaffCode(link, unit);

                    MySqlCommand^ staffCommand = gcnew MySqlCommand(
                        "INSERT INTO administrative_staff (person_no, staff_code, job_title, hired_on) "
                        "VALUES (@key, @code, @jobTitle, @hired)", link, unit);
                    staffCommand->Parameters->AddWithValue("@key", newNo);
                    staffCommand->Parameters->AddWithValue("@code", issued);
                    addStaffValues(staffCommand, item);
                    staffCommand->ExecuteNonQuery();

                    unit->Commit();
                    item->PersonNo = newNo;
                    item->StaffCode = issued;
                    return newNo;
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }
        }

        // the staff code is issued once and never changes
        virtual bool update(AdministrativeStaff^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    PersonWriter::updatePerson(link, unit, item);

                    MySqlCommand^ staffCommand = gcnew MySqlCommand(
                        "UPDATE administrative_staff SET job_title = @jobTitle, hired_on = @hired "
                        "WHERE person_no = @key", link, unit);
                    addStaffValues(staffCommand, item);
                    staffCommand->Parameters->AddWithValue("@key", item->PersonNo);
                    bool changed = staffCommand->ExecuteNonQuery() > 0;

                    unit->Commit();
                    return changed;
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }
        }

        // someone with audit trail entries can't be deleted, and the rollback keeps the sign in account
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ staffCommand = gcnew MySqlCommand(
                        "DELETE FROM administrative_staff WHERE person_no = @key", link, unit);
                    staffCommand->Parameters->AddWithValue("@key", key);
                    bool removed = staffCommand->ExecuteNonQuery() > 0;

                    PersonWriter::deletePerson(link, unit, key);

                    unit->Commit();
                    return removed;
                }
                catch (Exception^)
                {
                    unit->Rollback();
                    throw;
                }
            }
            finally { link->Close(); }
        }
    };
}
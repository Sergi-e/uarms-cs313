#pragma once
#include "IRepository.h"
#include "PersonRowMapper.h"
#include "PersonWriter.h"
#include "../entities/LecturerLine.h"
#include "../services/PasswordVault.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class LecturerRepository : public IRepository<Lecturer^>
    {
    public:
        property String^ CreatedUsername;
        property String^ TemporaryPassword;

    private:
        static void addLecturerValues(MySqlCommand^ command, Lecturer^ item)
        {
            command->Parameters->AddWithValue("@department", item->DepartmentNo);
            command->Parameters->AddWithValue("@academicRank", PersonWriter::textOrNull(item->AcademicRank));
            command->Parameters->AddWithValue("@qualification", PersonWriter::textOrNull(item->HighestQualification));
            command->Parameters->AddWithValue("@hired", item->HiredOn);
            command->Parameters->AddWithValue("@contract", item->ContractType);
        }

        // next code after the highest one, LC-028 and so on
        static String^ issueStaffCode(MySqlConnection^ link, MySqlTransaction^ unit)
        {
            MySqlCommand^ command = gcnew MySqlCommand(
                "SELECT COALESCE(MAX(CAST(SUBSTRING(staff_code, 4) AS UNSIGNED)), 0) + 1 FROM lecturers", link, unit);
            int next = Convert::ToInt32(command->ExecuteScalar());
            return String::Format("LC-{0:000}", next);
        }

        static String^ issueUsername(MySqlConnection^ link, MySqlTransaction^ unit, Lecturer^ item)
        {
            String^ baseName = String::Empty;
            if (!String::IsNullOrWhiteSpace(item->GivenName))
                baseName += item->GivenName->Substring(0, 1);
            if (!String::IsNullOrWhiteSpace(item->Surname))
                baseName += "." + item->Surname;

            System::Text::StringBuilder^ cleanName = gcnew System::Text::StringBuilder();
            for each (Char letter in baseName->ToLowerInvariant())
                if (Char::IsLetterOrDigit(letter) || letter == '.')
                    cleanName->Append(letter);
            baseName = cleanName->ToString()->Trim('.');
            if (String::IsNullOrWhiteSpace(baseName))
                baseName = "lecturer";

            String^ username = baseName;
            int suffix = 1;
            while (true)
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    "SELECT COUNT(*) FROM login_accounts WHERE username = @username", link, unit);
                lookup->Parameters->AddWithValue("@username", username);
                if (Convert::ToInt32(lookup->ExecuteScalar()) == 0)
                    return username;
                username = baseName + suffix.ToString();
                suffix++;
            }
        }

        static void addLecturerAccount(MySqlConnection^ link, MySqlTransaction^ unit,
            int personNo, String^ username, String^ temporaryPassword)
        {
            String^ saltText = PasswordVault::newSalt();
            MySqlCommand^ command = gcnew MySqlCommand(
                "INSERT INTO login_accounts (person_no, username, password_salt, password_digest, access_role) "
                "VALUES (@person, @username, @salt, @digest, 'Lecturer')", link, unit);
            command->Parameters->AddWithValue("@person", personNo);
            command->Parameters->AddWithValue("@username", username);
            command->Parameters->AddWithValue("@salt", saltText);
            command->Parameters->AddWithValue("@digest", PasswordVault::digestFor(saltText, temporaryPassword));
            command->ExecuteNonQuery();
        }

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

        static List<LecturerLine^>^ fetchRoster(String^ filter)
        {
            List<LecturerLine^>^ lines = gcnew List<LecturerLine^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                String^ sqlText =
                    "SELECT l.person_no, l.staff_code, CONCAT(p.surname, ', ', p.given_name) AS full_name, "
                    "d.department_name, l.academic_rank, l.contract_type "
                    "FROM lecturers l JOIN people p ON p.person_no = l.person_no "
                    "JOIN departments d ON d.department_no = l.department_no ";
                bool searching = !String::IsNullOrWhiteSpace(filter);
                if (searching)
                    sqlText += "WHERE l.staff_code LIKE @filter OR p.surname LIKE @filter OR p.given_name LIKE @filter ";
                sqlText += "ORDER BY p.surname, p.given_name LIMIT 200";

                MySqlCommand^ command = gcnew MySqlCommand(sqlText, link);
                if (searching)
                    command->Parameters->AddWithValue("@filter", "%" + filter->Trim() + "%");

                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    while (rows->Read())
                    {
                        LecturerLine^ line = gcnew LecturerLine();
                        line->PersonNo = Convert::ToInt32(rows["person_no"]);
                        line->StaffCode = DatabaseGateway::textFrom(rows["staff_code"]);
                        line->FullName = DatabaseGateway::textFrom(rows["full_name"]);
                        line->DepartmentName = DatabaseGateway::textFrom(rows["department_name"]);
                        line->AcademicRank = DatabaseGateway::textFrom(rows["academic_rank"]);
                        line->ContractType = DatabaseGateway::textFrom(rows["contract_type"]);
                        lines->Add(line);
                    }
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return lines;
        }

        virtual List<Lecturer^>^ fetchAll() { return fetchAllLecturers(); }

        virtual List<Lecturer^>^ fetchPage(int offset, int size)
        {
            List<Lecturer^>^ page = gcnew List<Lecturer^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::LecturerSelect + " ORDER BY p.surname, p.given_name LIMIT @size OFFSET @offset", link);
                lookup->Parameters->AddWithValue("@size", size);
                lookup->Parameters->AddWithValue("@offset", offset);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        page->Add(PersonRowMapper::readLecturer(rows));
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
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM lecturers", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Lecturer^ fetchById(int key) { return fetchLecturer(key); }

        virtual int insert(Lecturer^ item)
        {
            CreatedUsername = nullptr;
            TemporaryPassword = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    int newNo = PersonWriter::insertPerson(link, unit, item);
                    String^ issued = issueStaffCode(link, unit);
                    String^ username = issueUsername(link, unit, item);
                    String^ temporaryPassword = PasswordVault::newTemporaryPassword();

                    MySqlCommand^ lecturerCommand = gcnew MySqlCommand(
                        "INSERT INTO lecturers (person_no, staff_code, department_no, academic_rank, "
                        "highest_qualification, hired_on, contract_type) "
                        "VALUES (@key, @code, @department, @academicRank, @qualification, @hired, @contract)",
                        link, unit);
                    lecturerCommand->Parameters->AddWithValue("@key", newNo);
                    lecturerCommand->Parameters->AddWithValue("@code", issued);
                    addLecturerValues(lecturerCommand, item);
                    lecturerCommand->ExecuteNonQuery();
                    addLecturerAccount(link, unit, newNo, username, temporaryPassword);

                    unit->Commit();
                    item->PersonNo = newNo;
                    item->StaffCode = issued;
                    CreatedUsername = username;
                    TemporaryPassword = temporaryPassword;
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

        virtual bool update(Lecturer^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    PersonWriter::updatePerson(link, unit, item);

                    MySqlCommand^ lecturerCommand = gcnew MySqlCommand(
                        "UPDATE lecturers SET department_no = @department, academic_rank = @academicRank, "
                        "highest_qualification = @qualification, hired_on = @hired, contract_type = @contract "
                        "WHERE person_no = @key", link, unit);
                    addLecturerValues(lecturerCommand, item);
                    lecturerCommand->Parameters->AddWithValue("@key", item->PersonNo);
                    bool changed = lecturerCommand->ExecuteNonQuery() > 0;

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

        // sections pointing at the lecturer block this
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ lecturerCommand = gcnew MySqlCommand(
                        "DELETE FROM lecturers WHERE person_no = @key", link, unit);
                    lecturerCommand->Parameters->AddWithValue("@key", key);
                    bool removed = lecturerCommand->ExecuteNonQuery() > 0;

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

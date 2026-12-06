#pragma once
#include "IRepository.h"
#include "PersonRowMapper.h"
#include "../entities/StudentLine.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class StudentRepository : public IRepository<Student^>
    {
    private:
        // optional columns go in as NULL when the box was left empty
        static Object^ textOrNull(String^ value)
        {
            if (String::IsNullOrWhiteSpace(value))
                return DBNull::Value;
            return value->Trim();
        }

        static void addPersonValues(MySqlCommand^ command, Student^ item)
        {
            command->Parameters->AddWithValue("@given", item->GivenName);
            command->Parameters->AddWithValue("@middle", textOrNull(item->MiddleNames));
            command->Parameters->AddWithValue("@surname", item->Surname);
            command->Parameters->AddWithValue("@born", item->BornOn);
            command->Parameters->AddWithValue("@sex", item->Sex);
            command->Parameters->AddWithValue("@nationality", textOrNull(item->Nationality));
            command->Parameters->AddWithValue("@email", item->EmailAddress);
            command->Parameters->AddWithValue("@phone", textOrNull(item->PhoneNumber));
            command->Parameters->AddWithValue("@address", textOrNull(item->HomeAddress));
            command->Parameters->AddWithValue("@photo", textOrNull(item->PhotoFile));
        }

        static void addStudentValues(MySqlCommand^ command, Student^ item)
        {
            command->Parameters->AddWithValue("@programme", item->ProgrammeNo);
            command->Parameters->AddWithValue("@year", item->IntakeYear);
            command->Parameters->AddWithValue("@level", item->CurrentLevel);
            command->Parameters->AddWithValue("@standing", item->Standing);
            command->Parameters->AddWithValue("@guardian", textOrNull(item->GuardianName));
            command->Parameters->AddWithValue("@guardianPhone", textOrNull(item->GuardianPhone));
            command->Parameters->AddWithValue("@school", textOrNull(item->PreviousSchool));
        }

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

        // the screen shows this short list, capped at 200 rows so a big school stays fast
        static List<StudentLine^>^ fetchRoster(String^ filter)
        {
            List<StudentLine^>^ lines = gcnew List<StudentLine^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                String^ sqlText =
                    "SELECT s.person_no, s.index_number, CONCAT(p.surname, ', ', p.given_name) AS full_name, "
                    "g.programme_name, s.current_level, s.standing "
                    "FROM students s JOIN people p ON p.person_no = s.person_no "
                    "JOIN programmes g ON g.programme_no = s.programme_no ";
                bool searching = !String::IsNullOrWhiteSpace(filter);
                if (searching)
                    sqlText += "WHERE s.index_number LIKE @filter OR p.surname LIKE @filter OR p.given_name LIKE @filter ";
                sqlText += "ORDER BY p.surname, p.given_name LIMIT 200";

                MySqlCommand^ command = gcnew MySqlCommand(sqlText, link);
                if (searching)
                    command->Parameters->AddWithValue("@filter", "%" + filter->Trim() + "%");

                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    while (rows->Read())
                    {
                        StudentLine^ line = gcnew StudentLine();
                        line->PersonNo = Convert::ToInt32(rows["person_no"]);
                        line->IndexNumber = DatabaseGateway::textFrom(rows["index_number"]);
                        line->FullName = DatabaseGateway::textFrom(rows["full_name"]);
                        line->ProgrammeName = DatabaseGateway::textFrom(rows["programme_name"]);
                        line->CurrentLevel = Convert::ToInt32(rows["current_level"]);
                        line->Standing = DatabaseGateway::textFrom(rows["standing"]);
                        lines->Add(line);
                    }
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return lines;
        }

        virtual List<Student^>^ fetchAll() { return fetchAllStudents(); }

        virtual List<Student^>^ fetchPage(int offset, int size)
        {
            List<Student^>^ page = gcnew List<Student^>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ lookup = gcnew MySqlCommand(
                    PersonRowMapper::StudentSelect + " ORDER BY p.surname, p.given_name LIMIT @size OFFSET @offset", link);
                lookup->Parameters->AddWithValue("@size", size);
                lookup->Parameters->AddWithValue("@offset", offset);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                        page->Add(PersonRowMapper::readStudent(rows));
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
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM students", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Student^ fetchById(int key) { return fetchStudent(key); }

        // people and students are saved together, so a failure leaves neither behind
        virtual int insert(Student^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ personCommand = gcnew MySqlCommand(
                        "INSERT INTO people (given_name, middle_names, surname, born_on, sex, nationality, "
                        "email_address, phone_number, home_address, photo_file) "
                        "VALUES (@given, @middle, @surname, @born, @sex, @nationality, @email, @phone, @address, @photo)",
                        link, unit);
                    addPersonValues(personCommand, item);
                    personCommand->ExecuteNonQuery();
                    int newNo = Convert::ToInt32(personCommand->LastInsertedId);

                    MySqlCommand^ numberCommand = gcnew MySqlCommand(
                        "SELECT issue_index_number(@programme, @year)", link, unit);
                    numberCommand->Parameters->AddWithValue("@programme", item->ProgrammeNo);
                    numberCommand->Parameters->AddWithValue("@year", item->IntakeYear);
                    String^ issued = Convert::ToString(numberCommand->ExecuteScalar());

                    MySqlCommand^ studentCommand = gcnew MySqlCommand(
                        "INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level, "
                        "standing, guardian_name, guardian_phone, previous_school) "
                        "VALUES (@key, @index, @programme, @year, @level, @standing, @guardian, @guardianPhone, @school)",
                        link, unit);
                    studentCommand->Parameters->AddWithValue("@key", newNo);
                    studentCommand->Parameters->AddWithValue("@index", issued);
                    addStudentValues(studentCommand, item);
                    studentCommand->ExecuteNonQuery();

                    unit->Commit();
                    item->PersonNo = newNo;
                    item->IndexNumber = issued;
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

        // the index number is issued once and never changes
        virtual bool update(Student^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ personCommand = gcnew MySqlCommand(
                        "UPDATE people SET given_name = @given, middle_names = @middle, surname = @surname, "
                        "born_on = @born, sex = @sex, nationality = @nationality, email_address = @email, "
                        "phone_number = @phone, home_address = @address, photo_file = @photo "
                        "WHERE person_no = @key", link, unit);
                    addPersonValues(personCommand, item);
                    personCommand->Parameters->AddWithValue("@key", item->PersonNo);
                    personCommand->ExecuteNonQuery();

                    MySqlCommand^ studentCommand = gcnew MySqlCommand(
                        "UPDATE students SET programme_no = @programme, intake_year = @year, current_level = @level, "
                        "standing = @standing, guardian_name = @guardian, guardian_phone = @guardianPhone, "
                        "previous_school = @school WHERE person_no = @key", link, unit);
                    addStudentValues(studentCommand, item);
                    studentCommand->Parameters->AddWithValue("@key", item->PersonNo);
                    bool changed = studentCommand->ExecuteNonQuery() > 0;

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

        // registrations and grades block the delete, and the rollback keeps the sign in account
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlTransaction^ unit = link->BeginTransaction();
                try
                {
                    MySqlCommand^ accountCommand = gcnew MySqlCommand(
                        "DELETE FROM login_accounts WHERE person_no = @key", link, unit);
                    accountCommand->Parameters->AddWithValue("@key", key);
                    accountCommand->ExecuteNonQuery();

                    MySqlCommand^ studentCommand = gcnew MySqlCommand(
                        "DELETE FROM students WHERE person_no = @key", link, unit);
                    studentCommand->Parameters->AddWithValue("@key", key);
                    bool removed = studentCommand->ExecuteNonQuery() > 0;

                    MySqlCommand^ personCommand = gcnew MySqlCommand(
                        "DELETE FROM people WHERE person_no = @key", link, unit);
                    personCommand->Parameters->AddWithValue("@key", key);
                    personCommand->ExecuteNonQuery();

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

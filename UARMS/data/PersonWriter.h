#pragma once
#include "DatabaseGateway.h"
#include "../entities/Person.h"

namespace UarmsCore {
    using namespace System;
    using namespace MySql::Data::MySqlClient;

    // students, lecturers and staff all sit on the people table, so its SQL lives here once
    public ref class PersonWriter abstract sealed
    {
    private:
        static void addPersonValues(MySqlCommand^ command, Person^ item)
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

    public:
        // optional columns go in as NULL when the box was left empty
        static Object^ textOrNull(String^ value)
        {
            if (String::IsNullOrWhiteSpace(value))
                return DBNull::Value;
            return value->Trim();
        }

        static int insertPerson(MySqlConnection^ link, MySqlTransaction^ unit, Person^ item)
        {
            MySqlCommand^ command = gcnew MySqlCommand(
                "INSERT INTO people (given_name, middle_names, surname, born_on, sex, nationality, "
                "email_address, phone_number, home_address, photo_file) "
                "VALUES (@given, @middle, @surname, @born, @sex, @nationality, @email, @phone, @address, @photo)",
                link, unit);
            addPersonValues(command, item);
            command->ExecuteNonQuery();
            return Convert::ToInt32(command->LastInsertedId);
        }

        static void updatePerson(MySqlConnection^ link, MySqlTransaction^ unit, Person^ item)
        {
            MySqlCommand^ command = gcnew MySqlCommand(
                "UPDATE people SET given_name = @given, middle_names = @middle, surname = @surname, "
                "born_on = @born, sex = @sex, nationality = @nationality, email_address = @email, "
                "phone_number = @phone, home_address = @address, photo_file = @photo "
                "WHERE person_no = @key", link, unit);
            addPersonValues(command, item);
            command->Parameters->AddWithValue("@key", item->PersonNo);
            command->ExecuteNonQuery();
        }

        static void deletePerson(MySqlConnection^ link, MySqlTransaction^ unit, int key)
        {
            MySqlCommand^ accountCommand = gcnew MySqlCommand(
                "DELETE FROM login_accounts WHERE person_no = @key", link, unit);
            accountCommand->Parameters->AddWithValue("@key", key);
            accountCommand->ExecuteNonQuery();

            MySqlCommand^ personCommand = gcnew MySqlCommand(
                "DELETE FROM people WHERE person_no = @key", link, unit);
            personCommand->Parameters->AddWithValue("@key", key);
            personCommand->ExecuteNonQuery();
        }
    };
}
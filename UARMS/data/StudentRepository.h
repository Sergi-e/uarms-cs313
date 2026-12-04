#pragma once
#include "DatabaseGateway.h"
#include "../entities/Student.h"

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
                    "SELECT p.person_no, p.given_name, p.surname, p.middle_names, p.born_on, p.sex, "
                    "p.nationality, p.email_address, p.phone_number, p.home_address, p.photo_file, "
                    "s.index_number, s.programme_no, s.intake_year, s.current_level, s.standing, "
                    "s.guardian_name, s.guardian_phone, s.previous_school "
                    "FROM people p JOIN students s ON s.person_no = p.person_no "
                    "ORDER BY p.surname, p.given_name", link);
                MySqlDataReader^ rows = lookup->ExecuteReader();
                try
                {
                    while (rows->Read())
                    {
                        Student^ learner = gcnew Student();
                        learner->PersonNo = Convert::ToInt32(rows["person_no"]);
                        learner->GivenName = DatabaseGateway::textFrom(rows["given_name"]);
                        learner->Surname = DatabaseGateway::textFrom(rows["surname"]);
                        learner->MiddleNames = DatabaseGateway::textFrom(rows["middle_names"]);
                        learner->BornOn = DatabaseGateway::dateFrom(rows["born_on"]);
                        learner->Sex = DatabaseGateway::textFrom(rows["sex"]);
                        learner->Nationality = DatabaseGateway::textFrom(rows["nationality"]);
                        learner->EmailAddress = DatabaseGateway::textFrom(rows["email_address"]);
                        learner->PhoneNumber = DatabaseGateway::textFrom(rows["phone_number"]);
                        learner->HomeAddress = DatabaseGateway::textFrom(rows["home_address"]);
                        learner->PhotoFile = DatabaseGateway::textFrom(rows["photo_file"]);
                        learner->IndexNumber = DatabaseGateway::textFrom(rows["index_number"]);
                        learner->ProgrammeNo = Convert::ToInt32(rows["programme_no"]);
                        learner->IntakeYear = Convert::ToInt32(rows["intake_year"]);
                        learner->CurrentLevel = Convert::ToInt32(rows["current_level"]);
                        learner->Standing = DatabaseGateway::textFrom(rows["standing"]);
                        learner->GuardianName = DatabaseGateway::textFrom(rows["guardian_name"]);
                        learner->GuardianPhone = DatabaseGateway::textFrom(rows["guardian_phone"]);
                        learner->PreviousSchool = DatabaseGateway::textFrom(rows["previous_school"]);
                        roster->Add(learner);
                    }
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return roster;
        }
    };
}

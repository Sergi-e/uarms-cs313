#pragma once
#include "DatabaseGateway.h"
#include "../entities/Student.h"
#include "../entities/Lecturer.h"
#include "../entities/AdministrativeStaff.h"

namespace UarmsCore {
    using namespace System;
    using namespace MySql::Data::MySqlClient;

    // all three repositories read people the same way, so the column lists
    // and the row-to-object code live here once
    public ref class PersonRowMapper abstract sealed
    {
    private:
        static void fillSharedColumns(Person^ target, MySqlDataReader^ rows)
        {
            target->PersonNo = Convert::ToInt32(rows["person_no"]);
            target->GivenName = DatabaseGateway::textFrom(rows["given_name"]);
            target->Surname = DatabaseGateway::textFrom(rows["surname"]);
            target->MiddleNames = DatabaseGateway::textFrom(rows["middle_names"]);
            target->BornOn = DatabaseGateway::dateFrom(rows["born_on"]);
            target->Sex = DatabaseGateway::textFrom(rows["sex"]);
            target->Nationality = DatabaseGateway::textFrom(rows["nationality"]);
            target->EmailAddress = DatabaseGateway::textFrom(rows["email_address"]);
            target->PhoneNumber = DatabaseGateway::textFrom(rows["phone_number"]);
            target->HomeAddress = DatabaseGateway::textFrom(rows["home_address"]);
            target->PhotoFile = DatabaseGateway::textFrom(rows["photo_file"]);
        }

    public:
        // each one joins people to a role table; callers add their own WHERE or ORDER BY
        literal String^ StudentSelect =
            L"SELECT p.person_no, p.given_name, p.surname, p.middle_names, p.born_on, p.sex, "
            L"p.nationality, p.email_address, p.phone_number, p.home_address, p.photo_file, "
            L"s.index_number, s.programme_no, s.intake_year, s.current_level, s.standing, "
            L"s.guardian_name, s.guardian_phone, s.previous_school "
            L"FROM people p JOIN students s ON s.person_no = p.person_no";

        literal String^ LecturerSelect =
            L"SELECT p.person_no, p.given_name, p.surname, p.middle_names, p.born_on, p.sex, "
            L"p.nationality, p.email_address, p.phone_number, p.home_address, p.photo_file, "
            L"l.staff_code, l.department_no, l.academic_rank, l.highest_qualification, "
            L"l.hired_on, l.contract_type "
            L"FROM people p JOIN lecturers l ON l.person_no = p.person_no";

        literal String^ StaffSelect =
            L"SELECT p.person_no, p.given_name, p.surname, p.middle_names, p.born_on, p.sex, "
            L"p.nationality, p.email_address, p.phone_number, p.home_address, p.photo_file, "
            L"a.staff_code, a.job_title, a.hired_on "
            L"FROM people p JOIN administrative_staff a ON a.person_no = p.person_no";

        static Student^ readStudent(MySqlDataReader^ rows)
        {
            Student^ learner = gcnew Student();
            fillSharedColumns(learner, rows);
            learner->IndexNumber = DatabaseGateway::textFrom(rows["index_number"]);
            learner->ProgrammeNo = Convert::ToInt32(rows["programme_no"]);
            learner->IntakeYear = Convert::ToInt32(rows["intake_year"]);
            learner->CurrentLevel = Convert::ToInt32(rows["current_level"]);
            learner->Standing = DatabaseGateway::textFrom(rows["standing"]);
            learner->GuardianName = DatabaseGateway::textFrom(rows["guardian_name"]);
            learner->GuardianPhone = DatabaseGateway::textFrom(rows["guardian_phone"]);
            learner->PreviousSchool = DatabaseGateway::textFrom(rows["previous_school"]);
            return learner;
        }

        static Lecturer^ readLecturer(MySqlDataReader^ rows)
        {
            Lecturer^ teacher = gcnew Lecturer();
            fillSharedColumns(teacher, rows);
            teacher->StaffCode = DatabaseGateway::textFrom(rows["staff_code"]);
            teacher->DepartmentNo = Convert::ToInt32(rows["department_no"]);
            teacher->AcademicRank = DatabaseGateway::textFrom(rows["academic_rank"]);
            teacher->HighestQualification = DatabaseGateway::textFrom(rows["highest_qualification"]);
            teacher->HiredOn = DatabaseGateway::dateFrom(rows["hired_on"]);
            teacher->ContractType = DatabaseGateway::textFrom(rows["contract_type"]);
            return teacher;
        }

        static AdministrativeStaff^ readStaffMember(MySqlDataReader^ rows)
        {
            AdministrativeStaff^ officer = gcnew AdministrativeStaff();
            fillSharedColumns(officer, rows);
            officer->StaffCode = DatabaseGateway::textFrom(rows["staff_code"]);
            officer->JobTitle = DatabaseGateway::textFrom(rows["job_title"]);
            officer->HiredOn = DatabaseGateway::dateFrom(rows["hired_on"]);
            return officer;
        }
    };
}
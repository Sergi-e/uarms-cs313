#pragma once
#include "../data/StudentRepository.h"
#include "../data/LecturerRepository.h"
#include "../data/AdministrativeStaffRepository.h"

namespace UarmsCore {
    using namespace System;

    // callers pass the role text from login_accounts and get the matching subclass back
    public ref class PersonFactory abstract sealed
    {
    public:
        static Person^ loadForAccount(String^ accessRole, int personNo)
        {
            if (accessRole == "Student") return StudentRepository::fetchStudent(personNo);
            if (accessRole == "Lecturer") return LecturerRepository::fetchLecturer(personNo);
            if (accessRole == "Admin") return AdministrativeStaffRepository::fetchStaffMember(personNo);
            throw gcnew ArgumentException("Unknown access role: " + accessRole);
        }

        static Person^ createBlank(String^ accessRole)
        {
            if (accessRole == "Student") return gcnew Student();
            if (accessRole == "Lecturer") return gcnew Lecturer();
            if (accessRole == "Admin") return gcnew AdministrativeStaff();
            throw gcnew ArgumentException("Unknown access role: " + accessRole);
        }
    };
}
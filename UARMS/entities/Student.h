#pragma once
#include "Person.h"

namespace UarmsCore {
    using namespace System;

    public ref class Student : public Person
    {
    public:
        property String^ IndexNumber;
        property int ProgrammeNo;
        property int IntakeYear;
        property int CurrentLevel;
        property String^ Standing;
        property String^ GuardianName;
        property String^ GuardianPhone;
        property String^ PreviousSchool;

        Student()
        {
            Standing = "Active";
            CurrentLevel = 100;
        }

        virtual String^ describeRole() override
        {
            return "Student, index " + IndexNumber;
        }
    };
}

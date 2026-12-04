#pragma once
#include "Person.h"

namespace UarmsCore {
    using namespace System;

    public ref class Lecturer : public Person
    {
    public:
        property String^ StaffCode;
        property int DepartmentNo;
        property String^ AcademicRank;
        property String^ HighestQualification;
        property DateTime HiredOn;
        property String^ ContractType;

        Lecturer() { ContractType = "Full-time"; }

        virtual String^ describeRole() override
        {
            return "Lecturer, staff code " + StaffCode;
        }
    };
}
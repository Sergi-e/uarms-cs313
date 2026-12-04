#pragma once
#include "Person.h"

namespace UarmsCore {
    using namespace System;

    public ref class AdministrativeStaff : public Person
    {
    public:
        property String^ StaffCode;
        property String^ JobTitle;
        property DateTime HiredOn;

        virtual String^ describeRole() override
        {
            return "Administrative staff, " + JobTitle;
        }
    };
}
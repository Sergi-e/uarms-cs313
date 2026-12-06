#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class AdministrativeStaffLine
    {
    public:
        property int PersonNo;
        property String^ StaffCode;
        property String^ FullName;
        property String^ JobTitle;
    };
}
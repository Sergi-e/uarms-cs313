#pragma once

namespace UarmsCore {
    using namespace System;

    // grid row
    public ref class LecturerLine
    {
    public:
        property int PersonNo;
        property String^ StaffCode;
        property String^ FullName;
        property String^ DepartmentName;
        property String^ AcademicRank;
        property String^ ContractType;
    };
}

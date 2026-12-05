#pragma once

namespace UarmsCore {
    using namespace System;

    // one row in either registration grid, so the unused columns just stay hidden
    public ref class RegistrationLine
    {
    public:
        property int Key;
        property String^ CourseCode;
        property String^ CourseTitle;
        property String^ TermName;
        property String^ LecturerName;
        property double Units;
        property int SeatsLeft;
        property String^ Status;
    };
}
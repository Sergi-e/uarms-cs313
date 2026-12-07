#pragma once

namespace UarmsCore {
    using namespace System;

    // only what the grid shows
    public ref class StudentLine
    {
    public:
        property int PersonNo;
        property String^ IndexNumber;
        property String^ FullName;
        property String^ ProgrammeName;
        property int CurrentLevel;
        property String^ Standing;
    };
}

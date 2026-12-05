#pragma once

namespace UarmsCore {
    using namespace System;

    // one student's grade row, used by the entry and approval screens
    public ref class GradeLine
    {
    public:
        property int RegistrationNo;
        property int EntryNo;
        property String^ IndexNumber;
        property String^ StudentName;
        property String^ CourseCode;
        property String^ TermName;
        property String^ ScoreText;
        property String^ LetterText;
        property String^ StateText;
    };
}
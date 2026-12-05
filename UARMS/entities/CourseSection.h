#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class CourseSection
    {
    private:
        int seatsValue;

    public:
        property int SectionNo;
        property int CourseNo;
        property int TermNo;
        property int LecturerNo;
        property String^ CourseCode;
        property String^ CourseTitle;
        property String^ AcademicYear;
        property String^ TermLabel;
        property String^ LecturerName;

        // registration will stop when this many students have signed up
        property int SeatLimit {
            int get() { return seatsValue; }
            void set(int value) {
                if (value < 1 || value > 300)
                    throw gcnew ArgumentException("The seat limit must be between 1 and 300.");
                seatsValue = value;
            }
        }

        CourseSection()
        {
            seatsValue = 60;
            CourseCode = String::Empty;
            CourseTitle = String::Empty;
            AcademicYear = String::Empty;
            TermLabel = String::Empty;
            LecturerName = String::Empty;
        }
    };
}
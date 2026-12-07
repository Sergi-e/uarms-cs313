#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class AcademicTerm
    {
    private:
        String^ yearText;

    public:
        property int TermNo;
        property String^ TermLabel;
        property DateTime StartsOn;
        property DateTime EndsOn;
        property bool TermOpen;

        property String^ AcademicYear {
            String^ get() { return yearText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value) || value->Trim()->Length > 9)
                    throw gcnew ArgumentException("An academic year of up to 9 characters is required.");
                yearText = value->Trim();
            }
        }

        AcademicTerm()
        {
            yearText = String::Empty;
            TermLabel = "Semester 1";
            StartsOn = DateTime::MinValue;
            EndsOn = DateTime::MinValue;
            TermOpen = false;
        }

        String^ displayName() { return yearText + " " + TermLabel; }

        // end has to be after start
        void checkDates()
        {
            if (DateTime::Compare(EndsOn, StartsOn) <= 0)
                throw gcnew ArgumentException("The term must end after it starts.");
        }
    };
}

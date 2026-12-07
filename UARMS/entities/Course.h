#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class Course
    {
    private:
        String^ codeText;
        String^ titleText;
        double unitsValue;

    public:
        property int CourseNo;
        property int ProgrammeNo;
        property String^ ProgrammeName;
        property int StudyLevel;
        property DateTime ArchivedOn;

        // stored in capitals
        property String^ CourseCode {
            String^ get() { return codeText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value) || value->Trim()->Length > 50)
                    throw gcnew ArgumentException("A course code of up to 50 characters is required.");
                codeText = value->Trim()->ToUpperInvariant();
            }
        }

        property String^ CourseTitle {
            String^ get() { return titleText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value) || value->Trim()->Length > 300)
                    throw gcnew ArgumentException("A course title of up to 300 characters is required.");
                titleText = value->Trim();
            }
        }

        // really 0.5 or 1, the form only offers those
        property double CreditHours {
            double get() { return unitsValue; }
            void set(double value) {
                if (value <= 0 || value > 3)
                    throw gcnew ArgumentException("A course is worth more than 0 and at most 3 units.");
                unitsValue = value;
            }
        }

        Course()
        {
            codeText = String::Empty;
            titleText = String::Empty;
            unitsValue = 1.0;
            ProgrammeName = String::Empty;
            StudyLevel = 100;
            ArchivedOn = DateTime::MinValue;
        }

        // no archive date means still active
        bool isArchived() { return DateTime::Compare(ArchivedOn, DateTime::MinValue) != 0; }
    };
}

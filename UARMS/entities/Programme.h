#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class Programme
    {
    private:
        String^ codeText;
        String^ nameText;
        int creditsValue;

    public:
        property int ProgrammeNo;
        property int DepartmentNo;
        property String^ DepartmentName;
        property String^ AwardType;
        property DateTime ArchivedOn;

        // saved in capitals so bsc-cs and BSC-CS can't both exist
        property String^ ProgrammeCode {
            String^ get() { return codeText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value) || value->Trim()->Length > 10)
                    throw gcnew ArgumentException("A programme code of up to 10 characters is required.");
                codeText = value->Trim()->ToUpperInvariant();
            }
        }

        property String^ ProgrammeName {
            String^ get() { return nameText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value))
                    throw gcnew ArgumentException("A programme name is required.");
                nameText = value->Trim();
            }
        }

        property int CreditsToGraduate {
            int get() { return creditsValue; }
            void set(int value) {
                if (value < 1)
                    throw gcnew ArgumentException("Credits to graduate must be at least 1.");
                creditsValue = value;
            }
        }

        Programme()
        {
            codeText = String::Empty;
            nameText = String::Empty;
            creditsValue = 120;
            AwardType = "BSc";
            DepartmentName = String::Empty;
            ArchivedOn = DateTime::MinValue;
        }

        // MinValue means the programme was never archived
        bool isArchived() { return DateTime::Compare(ArchivedOn, DateTime::MinValue) != 0; }
    };
}
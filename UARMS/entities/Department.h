#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class Department
    {
    private:
        String^ nameText;

    public:
        property int DepartmentNo;
        property DateTime ArchivedOn;

        property String^ DepartmentName {
            String^ get() { return nameText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value))
                    throw gcnew ArgumentException("A department name is required.");
                nameText = value->Trim();
            }
        }

        Department()
        {
            nameText = String::Empty;
            DepartmentNo = 0;
            ArchivedOn = DateTime::MinValue;
        }

        // date is MinValue when it was never archived
        bool isArchived() { return DateTime::Compare(ArchivedOn, DateTime::MinValue) != 0; }
    };
}

#pragma once

namespace UarmsCore {
    using namespace System;

    // Base class for every human recorded in the system.
    public ref class Person abstract
    {
    private:
        String^ givenNameText;
        String^ surnameText;
        String^ emailText;

    public:
        property int PersonNo;
        property String^ MiddleNames;
        property DateTime BornOn;
        property String^ Sex;
        property String^ Nationality;
        property String^ PhoneNumber;
        property String^ HomeAddress;
        property String^ PhotoFile;

        property String^ GivenName {
            String^ get() { return givenNameText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value))
                    throw gcnew ArgumentException("A given name is required.");
                givenNameText = value->Trim();
            }
        }

        property String^ Surname {
            String^ get() { return surnameText; }
            void set(String^ value) {
                if (String::IsNullOrWhiteSpace(value))
                    throw gcnew ArgumentException("A surname is required.");
                surnameText = value->Trim();
            }
        }

        property String^ EmailAddress {
            String^ get() { return emailText; }
            void set(String^ value) {
                if (value == nullptr || !value->Contains("@"))
                    throw gcnew ArgumentException("A valid email address is required.");
                emailText = value->Trim();
            }
        }

        Person()
        {
            givenNameText = String::Empty;
            surnameText = String::Empty;
            emailText = String::Empty;
            PersonNo = 0;
        }

        String^ fullName() { return givenNameText + " " + surnameText; }

        // Each subclass states its own role.
        virtual String^ describeRole() abstract;

        virtual String^ ToString() override
        {
            return fullName() + " (" + describeRole() + ")";
        }
    };
}
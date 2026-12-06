#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class Fee
    {
    private:
        Decimal billedValue;
        Decimal settledValue;

    public:
        property int LedgerNo;
        property int StudentNo;
        property int TermNo;
        property String^ IndexNumber;
        property String^ StudentName;
        property String^ TermName;
        property DateTime LastPaymentOn;

        property Decimal AmountBilled {
            Decimal get() { return billedValue; }
            void set(Decimal value) {
                if (Decimal::Compare(value, Decimal::Zero) <= 0)
                    throw gcnew ArgumentException("The amount billed must be more than zero.");
                billedValue = value;
            }
        }

        property Decimal AmountSettled {
            Decimal get() { return settledValue; }
            void set(Decimal value) {
                if (Decimal::Compare(value, Decimal::Zero) < 0)
                    throw gcnew ArgumentException("The amount settled can't be negative.");
                settledValue = value;
            }
        }

        property Decimal Balance {
            Decimal get() { return Decimal::Subtract(billedValue, settledValue); }
        }

        property String^ LastPaymentText {
            String^ get() { return hasPaymentDate() ? LastPaymentOn.ToString("dd MMM yyyy") : "None"; }
        }

        Fee()
        {
            billedValue = Decimal::Zero;
            settledValue = Decimal::Zero;
            IndexNumber = String::Empty;
            StudentName = String::Empty;
            TermName = String::Empty;
            LastPaymentOn = DateTime::MinValue;
        }

        bool hasPaymentDate() { return DateTime::Compare(LastPaymentOn, DateTime::MinValue) != 0; }

        // the two amounts are set one at a time, so they can only be compared once both are in
        void validate()
        {
            if (Decimal::Compare(settledValue, billedValue) > 0)
                throw gcnew ArgumentException("The amount settled can't be more than the amount billed.");
            if (Decimal::Compare(settledValue, Decimal::Zero) > 0 && !hasPaymentDate())
                throw gcnew ArgumentException("Enter the date of the last payment.");
        }
    };
}
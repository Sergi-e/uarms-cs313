#pragma once
#include "../entities/Person.h"

namespace UarmsCore {
    using namespace System;

    // static so any form can check who is signed in without passing it around
    public ref class SessionContext abstract sealed
    {
    public:
        static property int AccountNo;
        static property String^ Username;
        static property String^ AccessRole;
        static property Person^ Holder;

        static void begin(int accountNo, String^ username, String^ role, Person^ holder)
        {
            AccountNo = accountNo;
            Username = username;
            AccessRole = role;
            Holder = holder;
        }

        static void end()
        {
            AccountNo = 0;
            Username = nullptr;
            AccessRole = nullptr;
            Holder = nullptr;
        }

        static bool isSignedIn() { return AccountNo != 0; }
    };
}
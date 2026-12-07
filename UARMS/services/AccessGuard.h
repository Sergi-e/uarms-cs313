#pragma once
#include "SessionContext.h"

namespace UarmsCore {
    using namespace System;

    public ref class AccessGuard abstract sealed
    {
    public:
        static bool isAdmin() { return SessionContext::AccessRole == "Admin"; }

        // first line of every screen
        static void require(String^ role)
        {
            if (SessionContext::AccessRole != role)
                throw gcnew UnauthorizedAccessException("This screen is only for the " + role + " role.");
        }
    };
}

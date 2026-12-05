#pragma once
#include "SessionContext.h"

namespace UarmsCore {
    using namespace System;

    public ref class AccessGuard abstract sealed
    {
    public:
        static bool isAdmin() { return SessionContext::AccessRole == "Admin"; }

        // each screen calls this first, so the menu isn't the only thing standing between a role and a screen
        static void require(String^ role)
        {
            if (SessionContext::AccessRole != role)
                throw gcnew UnauthorizedAccessException("This screen is only for the " + role + " role.");
        }
    };
}
#pragma once
#include "../data/DatabaseGateway.h"
#include "PasswordVault.h"
#include "PersonFactory.h"
#include "SessionContext.h"

namespace UarmsCore {
    using namespace System;
    using namespace MySql::Data::MySqlClient;

    public ref class SignInService abstract sealed
    {
    private:
        // the stored procedure counts failures and sets the 15 minute lock after the fifth
        static void recordAttempt(MySqlConnection^ link, String^ username, bool succeeded)
        {
            MySqlCommand^ noteCommand = gcnew MySqlCommand("CALL note_login_attempt(@name, @ok)", link);
            noteCommand->Parameters->AddWithValue("@name", username);
            noteCommand->Parameters->AddWithValue("@ok", succeeded ? 1 : 0);
            noteCommand->ExecuteNonQuery();
        }

    public:
        // when this returns false, failureNotice holds the message to show
        static bool trySignIn(String^ username, String^ typedPassword, String^% failureNotice)
        {
            if (String::IsNullOrWhiteSpace(username) || String::IsNullOrEmpty(typedPassword))
            {
                failureNotice = "Enter both a username and a password.";
                return false;
            }
            String^ cleanName = username->Trim();

            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                // lock_active is worked out in SQL so the app and database clocks can't disagree
                MySqlCommand^ accountLookup = gcnew MySqlCommand(
                    "SELECT account_no, person_no, password_salt, password_digest, access_role, "
                    "account_enabled, (locked_until IS NOT NULL AND locked_until > NOW()) AS lock_active, "
                    "locked_until FROM login_accounts WHERE username = @name", link);
                accountLookup->Parameters->AddWithValue("@name", cleanName);

                bool found = false;
                bool enabled = false;
                bool locked = false;
                int accountNo = 0;
                int personNo = 0;
                String^ saltText = String::Empty;
                String^ storedDigest = String::Empty;
                String^ roleText = String::Empty;
                String^ unlockText = String::Empty;

                MySqlDataReader^ rows = accountLookup->ExecuteReader();
                try
                {
                    if (rows->Read())
                    {
                        found = true;
                        accountNo = Convert::ToInt32(rows["account_no"]);
                        personNo = Convert::ToInt32(rows["person_no"]);
                        saltText = DatabaseGateway::textFrom(rows["password_salt"]);
                        storedDigest = DatabaseGateway::textFrom(rows["password_digest"]);
                        roleText = DatabaseGateway::textFrom(rows["access_role"]);
                        enabled = Convert::ToInt32(rows["account_enabled"]) == 1;
                        locked = Convert::ToInt32(rows["lock_active"]) == 1;
                        unlockText = DatabaseGateway::textFrom(rows["locked_until"]);
                    }
                }
                finally { rows->Close(); }

                if (!found)
                {
                    // same wording as a wrong password, so nobody can tell which usernames exist
                    failureNotice = "Username or password is incorrect.";
                    return false;
                }
                if (!enabled)
                {
                    failureNotice = "This account is disabled. Contact the registry.";
                    return false;
                }
                // checked before the password so a locked account can't be guessed at
                if (locked)
                {
                    failureNotice = "Too many failed attempts. The account is locked until " + unlockText + ".";
                    return false;
                }

                bool passwordOk = PasswordVault::matches(saltText, typedPassword, storedDigest);
                recordAttempt(link, cleanName, passwordOk);
                if (!passwordOk)
                {
                    failureNotice = "Username or password is incorrect.";
                    return false;
                }

                Person^ holder = PersonFactory::loadForAccount(roleText, personNo);
                SessionContext::begin(accountNo, cleanName, roleText, holder);
                return true;
            }
            finally { link->Close(); }
        }
    };
}
#pragma once

namespace UarmsCore {
    using namespace System;
    using namespace System::Text;
    using namespace System::Security::Cryptography;

    public ref class PasswordVault abstract sealed
    {
    public:
        // has to match SHA2(CONCAT(salt, password), 256) from the seed script,
        // otherwise none of the demo accounts can sign in
        static String^ digestFor(String^ saltText, String^ typedPassword)
        {
            array<Byte>^ rawBytes = Encoding::UTF8->GetBytes(saltText + typedPassword);
            SHA256^ hasher = SHA256::Create();
            array<Byte>^ hashBytes = hasher->ComputeHash(rawBytes);
            delete hasher;
            // MySQL gives lowercase hex, BitConverter gives uppercase with dashes
            return BitConverter::ToString(hashBytes)->Replace("-", "")->ToLowerInvariant();
        }

        static bool matches(String^ saltText, String^ typedPassword, String^ storedDigest)
        {
            return String::Equals(digestFor(saltText, typedPassword), storedDigest,
                                  StringComparison::OrdinalIgnoreCase);
        }

        // 16 hex characters to fit password_salt. nothing calls this yet,
        // it's for creating accounts from the app later
        static String^ newSalt()
        {
            array<Byte>^ randomBytes = gcnew array<Byte>(8);
            RandomNumberGenerator^ generator = RandomNumberGenerator::Create();
            generator->GetBytes(randomBytes);
            delete generator;
            return BitConverter::ToString(randomBytes)->Replace("-", "")->ToLowerInvariant();
        }
    };
}
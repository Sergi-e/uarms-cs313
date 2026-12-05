#pragma once
#include "../data/DatabaseGateway.h"
#include "SessionContext.h"

namespace UarmsCore {
    using namespace System;
    using namespace MySql::Data::MySqlClient;

    public ref class AuditLogger abstract sealed
    {
    public:
        // a failed log write must never undo or block the action it describes
        static void log(String^ action, String^ table, int key, String^ detail)
        {
            try
            {
                MySqlConnection^ link = DatabaseGateway::openLink();
                try
                {
                    MySqlCommand^ command = gcnew MySqlCommand(
                        "INSERT INTO audit_trail (account_no, action_taken, target_table, target_key, detail_text) "
                        "VALUES (@account, @action, @table, @key, @detail)", link);
                    if (SessionContext::AccountNo == 0)
                        command->Parameters->AddWithValue("@account", DBNull::Value);
                    else
                        command->Parameters->AddWithValue("@account", SessionContext::AccountNo);
                    command->Parameters->AddWithValue("@action", action);
                    command->Parameters->AddWithValue("@table", table);
                    command->Parameters->AddWithValue("@key", key);
                    command->Parameters->AddWithValue("@detail", detail);
                    command->ExecuteNonQuery();
                }
                finally { link->Close(); }
            }
            catch (Exception^) { }
        }
    };
}
#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/Fee.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class FeeRepository : public IRepository<Fee^>
    {
    private:
        literal String^ SelectColumns =
            L"SELECT f.ledger_no, f.student_no, s.index_number, CONCAT(p.surname, ', ', p.given_name) AS student_name, "
            L"f.term_no, CONCAT(t.academic_year, ' ', t.term_label) AS term_name, "
            L"f.amount_billed, f.amount_settled, f.last_payment_on "
            L"FROM fee_ledger f JOIN students s ON s.person_no = f.student_no "
            L"JOIN people p ON p.person_no = f.student_no "
            L"JOIN academic_terms t ON t.term_no = f.term_no";

        static Fee^ readFee(MySqlDataReader^ rows)
        {
            Fee^ line = gcnew Fee();
            line->LedgerNo = Convert::ToInt32(rows["ledger_no"]);
            line->StudentNo = Convert::ToInt32(rows["student_no"]);
            line->IndexNumber = DatabaseGateway::textFrom(rows["index_number"]);
            line->StudentName = DatabaseGateway::textFrom(rows["student_name"]);
            line->TermNo = Convert::ToInt32(rows["term_no"]);
            line->TermName = DatabaseGateway::textFrom(rows["term_name"]);
            line->AmountBilled = Convert::ToDecimal(rows["amount_billed"]);
            line->AmountSettled = Convert::ToDecimal(rows["amount_settled"]);
            line->LastPaymentOn = DatabaseGateway::dateFrom(rows["last_payment_on"]);
            return line;
        }

        static List<Fee^>^ loadList(MySqlCommand^ command)
        {
            List<Fee^>^ found = gcnew List<Fee^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readFee(rows));
            }
            finally { rows->Close(); }
            return found;
        }

        // no payment yet goes in as NULL
        static Object^ dateOrNull(DateTime when)
        {
            if (DateTime::Compare(when, DateTime::MinValue) == 0)
                return DBNull::Value;
            return when;
        }

        static void addFeeValues(MySqlCommand^ command, Fee^ item)
        {
            command->Parameters->AddWithValue("@student", item->StudentNo);
            command->Parameters->AddWithValue("@term", item->TermNo);
            command->Parameters->AddWithValue("@billed", item->AmountBilled);
            command->Parameters->AddWithValue("@settled", item->AmountSettled);
            command->Parameters->AddWithValue("@paidOn", dateOrNull(item->LastPaymentOn));
        }

    public:
        static List<KeyValuePair<int, String^>>^ fetchTermChoices()
        {
            List<KeyValuePair<int, String^>>^ terms = gcnew List<KeyValuePair<int, String^>>();
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "SELECT term_no, CONCAT(academic_year, ' ', term_label) AS term_name "
                    "FROM academic_terms ORDER BY academic_year DESC, term_label", link);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    while (rows->Read())
                        terms->Add(KeyValuePair<int, String^>(
                            Convert::ToInt32(rows["term_no"]), DatabaseGateway::textFrom(rows["term_name"])));
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return terms;
        }

        // the screen shows this list, capped at 200 rows so a big school stays fast
        static List<Fee^>^ fetchLedger(String^ filter)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                String^ sqlText = SelectColumns;
                bool searching = !String::IsNullOrWhiteSpace(filter);
                if (searching)
                    sqlText += " WHERE s.index_number LIKE @filter OR p.surname LIKE @filter OR p.given_name LIKE @filter";
                sqlText += " ORDER BY p.surname, p.given_name, f.term_no LIMIT 200";

                MySqlCommand^ command = gcnew MySqlCommand(sqlText, link);
                if (searching)
                    command->Parameters->AddWithValue("@filter", "%" + filter->Trim() + "%");
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<Fee^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " ORDER BY f.ledger_no", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<Fee^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " ORDER BY f.ledger_no LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual int countAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM fee_ledger", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual Fee^ fetchById(int key)
        {
            Fee^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE f.ledger_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readFee(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        virtual int insert(Fee^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO fee_ledger (student_no, term_no, amount_billed, amount_settled, last_payment_on) "
                    "VALUES (@student, @term, @billed, @settled, @paidOn)", link);
                addFeeValues(command, item);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(Fee^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE fee_ledger SET student_no = @student, term_no = @term, amount_billed = @billed, "
                    "amount_settled = @settled, last_payment_on = @paidOn WHERE ledger_no = @key", link);
                addFeeValues(command, item);
                command->Parameters->AddWithValue("@key", item->LedgerNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("DELETE FROM fee_ledger WHERE ledger_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}s
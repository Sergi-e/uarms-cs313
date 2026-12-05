#pragma once
#include "IRepository.h"
#include "DatabaseGateway.h"
#include "../entities/AcademicTerm.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace MySql::Data::MySqlClient;

    public ref class AcademicTermRepository : public IRepository<AcademicTerm^>
    {
    private:
        literal String^ SelectColumns =
            L"SELECT term_no, academic_year, term_label, starts_on, ends_on, term_open FROM academic_terms";

        static AcademicTerm^ readTerm(MySqlDataReader^ rows)
        {
            AcademicTerm^ period = gcnew AcademicTerm();
            period->TermNo = Convert::ToInt32(rows["term_no"]);
            period->AcademicYear = DatabaseGateway::textFrom(rows["academic_year"]);
            period->TermLabel = DatabaseGateway::textFrom(rows["term_label"]);
            period->StartsOn = DatabaseGateway::dateFrom(rows["starts_on"]);
            period->EndsOn = DatabaseGateway::dateFrom(rows["ends_on"]);
            period->TermOpen = Convert::ToInt32(rows["term_open"]) == 1;
            return period;
        }

        // the database columns allow NULL, so an empty date has to go in as NULL
        static Object^ dateOrNull(DateTime when)
        {
            if (DateTime::Compare(when, DateTime::MinValue) == 0)
                return DBNull::Value;
            return when;
        }

        static List<AcademicTerm^>^ loadList(MySqlCommand^ command)
        {
            List<AcademicTerm^>^ found = gcnew List<AcademicTerm^>();
            MySqlDataReader^ rows = command->ExecuteReader();
            try
            {
                while (rows->Read())
                    found->Add(readTerm(rows));
            }
            finally { rows->Close(); }
            return found;
        }

    public:
        virtual List<AcademicTerm^>^ fetchAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " ORDER BY academic_year DESC, term_label", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual List<AcademicTerm^>^ fetchPage(int offset, int size)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " ORDER BY academic_year DESC, term_label LIMIT @size OFFSET @offset", link);
                command->Parameters->AddWithValue("@size", size);
                command->Parameters->AddWithValue("@offset", offset);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        // registration only lets students pick from terms that are open
        List<AcademicTerm^>^ fetchOpenTerms()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    SelectColumns + " WHERE term_open = 1 ORDER BY academic_year DESC, term_label", link);
                return loadList(command);
            }
            finally { link->Close(); }
        }

        virtual int countAll()
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("SELECT COUNT(*) FROM academic_terms", link);
                return Convert::ToInt32(command->ExecuteScalar());
            }
            finally { link->Close(); }
        }

        virtual AcademicTerm^ fetchById(int key)
        {
            AcademicTerm^ found = nullptr;
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(SelectColumns + " WHERE term_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                MySqlDataReader^ rows = command->ExecuteReader();
                try
                {
                    if (rows->Read())
                        found = readTerm(rows);
                }
                finally { rows->Close(); }
            }
            finally { link->Close(); }
            return found;
        }

        virtual int insert(AcademicTerm^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "INSERT INTO academic_terms (academic_year, term_label, starts_on, ends_on, term_open) "
                    "VALUES (@year, @label, @starts, @ends, @open)", link);
                command->Parameters->AddWithValue("@year", item->AcademicYear);
                command->Parameters->AddWithValue("@label", item->TermLabel);
                command->Parameters->AddWithValue("@starts", dateOrNull(item->StartsOn));
                command->Parameters->AddWithValue("@ends", dateOrNull(item->EndsOn));
                command->Parameters->AddWithValue("@open", item->TermOpen ? 1 : 0);
                command->ExecuteNonQuery();
                return Convert::ToInt32(command->LastInsertedId);
            }
            finally { link->Close(); }
        }

        virtual bool update(AcademicTerm^ item)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand(
                    "UPDATE academic_terms SET academic_year = @year, term_label = @label, starts_on = @starts, "
                    "ends_on = @ends, term_open = @open WHERE term_no = @key", link);
                command->Parameters->AddWithValue("@year", item->AcademicYear);
                command->Parameters->AddWithValue("@label", item->TermLabel);
                command->Parameters->AddWithValue("@starts", dateOrNull(item->StartsOn));
                command->Parameters->AddWithValue("@ends", dateOrNull(item->EndsOn));
                command->Parameters->AddWithValue("@open", item->TermOpen ? 1 : 0);
                command->Parameters->AddWithValue("@key", item->TermNo);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }

        // a real delete, the database refuses it when sections already use the term
        virtual bool remove(int key)
        {
            MySqlConnection^ link = DatabaseGateway::openLink();
            try
            {
                MySqlCommand^ command = gcnew MySqlCommand("DELETE FROM academic_terms WHERE term_no = @key", link);
                command->Parameters->AddWithValue("@key", key);
                return command->ExecuteNonQuery() > 0;
            }
            finally { link->Close(); }
        }
    };
}
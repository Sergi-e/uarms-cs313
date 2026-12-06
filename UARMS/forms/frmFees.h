#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/FeeRepository.h"
#include "../data/StudentRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmFees : public Form
    {
    public:
        frmFees()
        {
            AccessGuard::require("Admin");
            store = gcnew FeeRepository();
            buildLayout();
            loadTermChoices();
            loadStudentChoices(String::Empty);
            clearForm();
            reloadGrid();
        }

    private:
        IRepository<Fee^>^ store;
        ComboBox^ comboStudent;
        ComboBox^ comboTerm;
        NumericUpDown^ inputAmountBilled;
        NumericUpDown^ inputAmountSettled;
        DateTimePicker^ pickerLastPayment;
        TextBox^ inputSearch;
        DataGridView^ gridFees;
        int selectedNo;

        Label^ makeLabel(String^ caption, int left, int top)
        {
            Label^ label = gcnew Label();
            label->Text = caption;
            label->SetBounds(left, top + 3, 125, 22);
            return label;
        }

        NumericUpDown^ makeMoneyBox(int top)
        {
            NumericUpDown^ box = gcnew NumericUpDown();
            box->DecimalPlaces = 2;
            box->Maximum = System::Decimal(10000000);
            box->SetBounds(150, top, 140, 26);
            return box;
        }

        Button^ makeButton(String^ caption, int left, int top, int width, EventHandler^ handler)
        {
            Button^ button = gcnew Button();
            button->Text = caption;
            button->SetBounds(left, top, width, 32);
            button->Click += handler;
            return button;
        }

        void buildLayout()
        {
            this->Text = "Fees";
            this->ClientSize = System::Drawing::Size(900, 600);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            comboStudent = gcnew ComboBox();
            comboStudent->DropDownStyle = ComboBoxStyle::DropDownList;
            comboStudent->SetBounds(150, 20, 420, 26);

            comboTerm = gcnew ComboBox();
            comboTerm->DropDownStyle = ComboBoxStyle::DropDownList;
            comboTerm->SetBounds(150, 58, 220, 26);

            inputAmountBilled = makeMoneyBox(96);
            inputAmountSettled = makeMoneyBox(134);

            // the tick box means "a payment has been made", unticked stores no date
            pickerLastPayment = gcnew DateTimePicker();
            pickerLastPayment->Format = DateTimePickerFormat::Short;
            pickerLastPayment->ShowCheckBox = true;
            pickerLastPayment->SetBounds(150, 172, 150, 26);

            inputSearch = gcnew TextBox();
            inputSearch->SetBounds(90, 278, 300, 26);

            gridFees = gcnew DataGridView();
            gridFees->SetBounds(20, 320, 860, 260);
            gridFees->ReadOnly = true;
            gridFees->AllowUserToAddRows = false;
            gridFees->RowHeadersVisible = false;
            gridFees->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridFees->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridFees->CellClick += gcnew DataGridViewCellEventHandler(this, &frmFees::onRowPicked);

            this->Controls->Add(makeLabel("Student:", 20, 20));
            this->Controls->Add(makeLabel("Term:", 20, 58));
            this->Controls->Add(makeLabel("Amount billed:", 20, 96));
            this->Controls->Add(makeLabel("Amount settled:", 20, 134));
            this->Controls->Add(makeLabel("Last payment:", 20, 172));
            this->Controls->Add(makeLabel("Search:", 20, 278));

            this->Controls->Add(comboStudent);
            this->Controls->Add(comboTerm);
            this->Controls->Add(inputAmountBilled);
            this->Controls->Add(inputAmountSettled);
            this->Controls->Add(pickerLastPayment);
            this->Controls->Add(inputSearch);
            this->Controls->Add(gridFees);

            this->Controls->Add(makeButton("Add New", 20, 222, 150, gcnew EventHandler(this, &frmFees::onAddClicked)));
            this->Controls->Add(makeButton("Save Changes", 185, 222, 150, gcnew EventHandler(this, &frmFees::onSaveClicked)));
            this->Controls->Add(makeButton("Delete Selected", 350, 222, 150, gcnew EventHandler(this, &frmFees::onDeleteClicked)));
            this->Controls->Add(makeButton("Clear Form", 515, 222, 150, gcnew EventHandler(this, &frmFees::onClearClicked)));
            this->Controls->Add(makeButton("Close", 680, 222, 150, gcnew EventHandler(this, &frmFees::onCloseClicked)));
            this->Controls->Add(makeButton("Search", 400, 275, 100, gcnew EventHandler(this, &frmFees::onSearchClicked)));
        }

        void loadTermChoices()
        {
            for each (KeyValuePair<int, String^> pair in FeeRepository::fetchTermChoices())
                comboTerm->Items->Add(gcnew ListChoice(pair.Key, pair.Value));
        }

        // the roster is capped at 200, so the search box narrows this list as well as the grid
        void loadStudentChoices(String^ filter)
        {
            comboStudent->Items->Clear();
            for each (StudentLine^ learner in StudentRepository::fetchRoster(filter))
                comboStudent->Items->Add(gcnew ListChoice(learner->PersonNo, learner->IndexNumber + " - " + learner->FullName));
        }

        void firstChoice(ComboBox^ combo)
        {
            if (combo->Items->Count > 0)
                combo->SelectedIndex = 0;
        }

        // a student who was filtered out of the list is added back so Save can't change the wrong person
        void selectOrAddChoice(ComboBox^ combo, int key, String^ text)
        {
            for each (Object^ item in combo->Items)
            {
                if (safe_cast<ListChoice^>(item)->Key == key)
                {
                    combo->SelectedItem = item;
                    return;
                }
            }
            ListChoice^ extra = gcnew ListChoice(key, text);
            combo->Items->Add(extra);
            combo->SelectedItem = extra;
        }

        void clearForm()
        {
            selectedNo = 0;
            firstChoice(comboStudent);
            firstChoice(comboTerm);
            inputAmountBilled->Value = System::Decimal(0);
            inputAmountSettled->Value = System::Decimal(0);
            pickerLastPayment->Value = DateTime::Today;
            pickerLastPayment->Checked = false;
        }

        void reloadGrid()
        {
            gridFees->DataSource = nullptr;
            gridFees->DataSource = FeeRepository::fetchLedger(inputSearch->Text);
            if (gridFees->Columns->Count > 0)
            {
                gridFees->Columns["LedgerNo"]->Visible = false;
                gridFees->Columns["StudentNo"]->Visible = false;
                gridFees->Columns["TermNo"]->Visible = false;
                gridFees->Columns["LastPaymentOn"]->Visible = false;
                gridFees->Columns["IndexNumber"]->HeaderText = "Index No";
                gridFees->Columns["StudentName"]->HeaderText = "Student";
                gridFees->Columns["TermName"]->HeaderText = "Term";
                gridFees->Columns["AmountBilled"]->HeaderText = "Billed";
                gridFees->Columns["AmountSettled"]->HeaderText = "Settled";
                gridFees->Columns["LastPaymentText"]->HeaderText = "Last payment";
                gridFees->Columns["AmountBilled"]->DefaultCellStyle->Format = "N2";
                gridFees->Columns["AmountSettled"]->DefaultCellStyle->Format = "N2";
                gridFees->Columns["Balance"]->DefaultCellStyle->Format = "N2";
            }
            gridFees->ClearSelection();
        }

        // the entity setters and validate() do the checking, so bad input throws from here
        Fee^ readFields()
        {
            if (comboStudent->SelectedItem == nullptr)
                throw gcnew ArgumentException("Pick a student first.");
            if (comboTerm->SelectedItem == nullptr)
                throw gcnew ArgumentException("Pick a term first. Add one under Academics if the list is empty.");
            Fee^ candidate = gcnew Fee();
            candidate->StudentNo = safe_cast<ListChoice^>(comboStudent->SelectedItem)->Key;
            candidate->TermNo = safe_cast<ListChoice^>(comboTerm->SelectedItem)->Key;
            candidate->AmountBilled = inputAmountBilled->Value;
            candidate->AmountSettled = inputAmountSettled->Value;
            if (pickerLastPayment->Checked)
                candidate->LastPaymentOn = pickerLastPayment->Value.Date;
            candidate->validate();
            return candidate;
        }

        void fillForm(Fee^ record)
        {
            selectedNo = record->LedgerNo;
            selectOrAddChoice(comboStudent, record->StudentNo, record->IndexNumber + " - " + record->StudentName);
            selectOrAddChoice(comboTerm, record->TermNo, record->TermName);
            inputAmountBilled->Value = record->AmountBilled;
            inputAmountSettled->Value = record->AmountSettled;
            if (record->hasPaymentDate())
            {
                pickerLastPayment->Value = record->LastPaymentOn;
                pickerLastPayment->Checked = true;
            }
            else
            {
                pickerLastPayment->Value = DateTime::Today;
                pickerLastPayment->Checked = false;
            }
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate")
                ? "That student already has a fee line for that term. Pick it in the list and save changes instead."
                : ex->Message;
            MessageBox::Show(notice, "Fees");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            try
            {
                fillForm(safe_cast<Fee^>(gridFees->Rows[e->RowIndex]->DataBoundItem));
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSearchClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                loadStudentChoices(inputSearch->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                Fee^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "fee_ledger", newNo, comboStudent->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a fee line from the list first.", "Fees");
                return;
            }
            try
            {
                Fee^ edited = readFields();
                edited->LedgerNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "fee_ledger", selectedNo, comboStudent->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a fee line from the list first.", "Fees");
                return;
            }
            if (MessageBox::Show("Delete this fee line?", "Fees", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = comboStudent->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "fee_ledger", selectedNo, named);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onClearClicked(Object^ sender, EventArgs^ e)
        {
            clearForm();
            gridFees->ClearSelection();
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
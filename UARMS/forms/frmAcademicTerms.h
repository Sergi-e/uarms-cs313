#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/AcademicTermRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmAcademicTerms : public Form
    {
    public:
        frmAcademicTerms()
        {
            AccessGuard::require("Admin");
            store = gcnew AcademicTermRepository();
            buildLayout();
            reloadGrid();
        }

    private:
        IRepository<AcademicTerm^>^ store;
        TextBox^ inputAcademicYear;
        ComboBox^ comboTermLabel;
        DateTimePicker^ pickerStartsOn;
        DateTimePicker^ pickerEndsOn;
        CheckBox^ checkTermOpen;
        DataGridView^ gridTerms;
        Button^ buttonAddNew;
        Button^ buttonSaveChanges;
        Button^ buttonDeleteSelected;
        Button^ buttonClose;
        int selectedNo;

        Label^ makeLabel(String^ caption, int top)
        {
            Label^ label = gcnew Label();
            label->Text = caption;
            label->SetBounds(20, top + 3, 140, 22);
            return label;
        }

        Button^ makeButton(String^ caption, int left, EventHandler^ handler)
        {
            Button^ button = gcnew Button();
            button->Text = caption;
            button->SetBounds(left, 225, 150, 32);
            button->Click += handler;
            return button;
        }

        void buildLayout()
        {
            this->Text = "Academic Terms";
            this->ClientSize = System::Drawing::Size(760, 520);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            inputAcademicYear = gcnew TextBox();
            inputAcademicYear->SetBounds(170, 20, 140, 26);

            comboTermLabel = gcnew ComboBox();
            comboTermLabel->DropDownStyle = ComboBoxStyle::DropDownList;
            comboTermLabel->Items->AddRange(gcnew array<Object^>{ "Semester 1", "Semester 2", "Summer" });
            comboTermLabel->SelectedIndex = 0;
            comboTermLabel->SetBounds(170, 60, 160, 26);

            pickerStartsOn = gcnew DateTimePicker();
            pickerStartsOn->Format = DateTimePickerFormat::Short;
            pickerStartsOn->SetBounds(170, 100, 140, 26);

            pickerEndsOn = gcnew DateTimePicker();
            pickerEndsOn->Format = DateTimePickerFormat::Short;
            pickerEndsOn->SetBounds(170, 140, 140, 26);

            checkTermOpen = gcnew CheckBox();
            checkTermOpen->Text = "Open for registration";
            checkTermOpen->SetBounds(170, 180, 250, 26);

            buttonAddNew = makeButton("Add New", 20, gcnew EventHandler(this, &frmAcademicTerms::onAddClicked));
            buttonSaveChanges = makeButton("Save Changes", 185, gcnew EventHandler(this, &frmAcademicTerms::onSaveClicked));
            buttonDeleteSelected = makeButton("Delete Selected", 350, gcnew EventHandler(this, &frmAcademicTerms::onDeleteClicked));
            buttonClose = makeButton("Close", 515, gcnew EventHandler(this, &frmAcademicTerms::onCloseClicked));

            gridTerms = gcnew DataGridView();
            gridTerms->SetBounds(20, 275, 720, 225);
            gridTerms->ReadOnly = true;
            gridTerms->AllowUserToAddRows = false;
            gridTerms->RowHeadersVisible = false;
            gridTerms->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridTerms->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridTerms->CellClick += gcnew DataGridViewCellEventHandler(this, &frmAcademicTerms::onRowPicked);

            this->Controls->Add(makeLabel("Academic year:", 20));
            this->Controls->Add(makeLabel("Term:", 60));
            this->Controls->Add(makeLabel("Starts on:", 100));
            this->Controls->Add(makeLabel("Ends on:", 140));
            this->Controls->Add(inputAcademicYear);
            this->Controls->Add(comboTermLabel);
            this->Controls->Add(pickerStartsOn);
            this->Controls->Add(pickerEndsOn);
            this->Controls->Add(checkTermOpen);
            this->Controls->Add(buttonAddNew);
            this->Controls->Add(buttonSaveChanges);
            this->Controls->Add(buttonDeleteSelected);
            this->Controls->Add(buttonClose);
            this->Controls->Add(gridTerms);
        }

        // a seeded term can have no dates, and the picker can't show year 0001
        DateTime usableDate(DateTime when)
        {
            if (when.Year < 1900) return DateTime::Today;
            return when;
        }

        void reloadGrid()
        {
            gridTerms->DataSource = nullptr;
            gridTerms->DataSource = store->fetchAll();
            if (gridTerms->Columns->Count > 0)
            {
                gridTerms->Columns["TermNo"]->HeaderText = "No";
                gridTerms->Columns["AcademicYear"]->HeaderText = "Year";
                gridTerms->Columns["TermLabel"]->HeaderText = "Term";
                gridTerms->Columns["StartsOn"]->HeaderText = "Starts";
                gridTerms->Columns["EndsOn"]->HeaderText = "Ends";
                gridTerms->Columns["TermOpen"]->HeaderText = "Open";
                gridTerms->Columns["StartsOn"]->DefaultCellStyle->Format = "dd MMM yyyy";
                gridTerms->Columns["EndsOn"]->DefaultCellStyle->Format = "dd MMM yyyy";
            }
            gridTerms->ClearSelection();
            selectedNo = 0;
            inputAcademicYear->Clear();
            comboTermLabel->SelectedIndex = 0;
            pickerStartsOn->Value = DateTime::Today;
            pickerEndsOn->Value = DateTime::Today;
            checkTermOpen->Checked = false;
        }

        AcademicTerm^ readFields()
        {
            AcademicTerm^ candidate = gcnew AcademicTerm();
            candidate->AcademicYear = inputAcademicYear->Text;
            candidate->TermLabel = comboTermLabel->Text;
            candidate->StartsOn = pickerStartsOn->Value.Date;
            candidate->EndsOn = pickerEndsOn->Value.Date;
            candidate->TermOpen = checkTermOpen->Checked;
            candidate->checkDates();
            return candidate;
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message;
            if (notice->Contains("Duplicate"))
                notice = "That academic year and term already exist.";
            else if (notice->Contains("foreign key"))
                notice = "Course sections already use this term, so it can't be deleted.";
            MessageBox::Show(notice, "Academic Terms");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            AcademicTerm^ picked = safe_cast<AcademicTerm^>(gridTerms->Rows[e->RowIndex]->DataBoundItem);
            selectedNo = picked->TermNo;
            inputAcademicYear->Text = picked->AcademicYear;
            comboTermLabel->Text = picked->TermLabel;
            pickerStartsOn->Value = usableDate(picked->StartsOn);
            pickerEndsOn->Value = usableDate(picked->EndsOn);
            checkTermOpen->Checked = picked->TermOpen;
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                AcademicTerm^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "academic_terms", newNo, fresh->displayName());
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a term from the list first.", "Academic Terms");
                return;
            }
            try
            {
                AcademicTerm^ edited = readFields();
                edited->TermNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "academic_terms", selectedNo, edited->displayName());
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a term from the list first.", "Academic Terms");
                return;
            }
            if (MessageBox::Show("Delete this term?", "Academic Terms", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = inputAcademicYear->Text + " " + comboTermLabel->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "academic_terms", selectedNo, named);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/ProgrammeRepository.h"
#include "../data/DepartmentRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmProgrammes : public Form
    {
    public:
        frmProgrammes()
        {
            // the guard runs first so a non admin never reaches the database
            AccessGuard::require("Admin");
            store = gcnew ProgrammeRepository();
            departmentStore = gcnew DepartmentRepository();
            buildLayout();
            loadDepartmentChoices();
            reloadGrid();
        }

    private:
        // typed as the interface on purpose, the form doesn't care which repository it gets
        IRepository<Programme^>^ store;
        IRepository<Department^>^ departmentStore;
        ComboBox^ comboDepartment;
        TextBox^ inputProgrammeCode;
        TextBox^ inputProgrammeName;
        ComboBox^ comboAwardType;
        NumericUpDown^ inputCredits;
        DataGridView^ gridProgrammes;
        Button^ buttonAddNew;
        Button^ buttonSaveChanges;
        Button^ buttonArchiveSelected;
        Button^ buttonClose;
        int selectedNo;

        Label^ makeLabel(String^ caption, int top)
        {
            Label^ label = gcnew Label();
            label->Text = caption;
            label->SetBounds(20, top + 3, 140, 22);
            return label;
        }

        // all four buttons share one row, only the left position changes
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
            this->Text = "Programmes";
            this->ClientSize = System::Drawing::Size(760, 560);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            comboDepartment = gcnew ComboBox();
            comboDepartment->DropDownStyle = ComboBoxStyle::DropDownList;
            comboDepartment->SetBounds(170, 20, 340, 26);

            inputProgrammeCode = gcnew TextBox();
            inputProgrammeCode->SetBounds(170, 60, 120, 26);

            inputProgrammeName = gcnew TextBox();
            inputProgrammeName->SetBounds(170, 100, 340, 26);

            comboAwardType = gcnew ComboBox();
            comboAwardType->DropDownStyle = ComboBoxStyle::DropDownList;
            comboAwardType->Items->AddRange(gcnew array<Object^>{ "BSc", "BA", "MSc", "MA", "PhD" });
            comboAwardType->SelectedIndex = 0;
            comboAwardType->SetBounds(170, 140, 120, 26);

            inputCredits = gcnew NumericUpDown();
            inputCredits->Minimum = 1;
            inputCredits->Maximum = 300;
            inputCredits->Value = 120;
            inputCredits->SetBounds(170, 180, 80, 26);

            buttonAddNew = makeButton("Add New", 20, gcnew EventHandler(this, &frmProgrammes::onAddClicked));
            buttonSaveChanges = makeButton("Save Changes", 185, gcnew EventHandler(this, &frmProgrammes::onSaveClicked));
            buttonArchiveSelected = makeButton("Archive Selected", 350, gcnew EventHandler(this, &frmProgrammes::onArchiveClicked));
            buttonClose = makeButton("Close", 515, gcnew EventHandler(this, &frmProgrammes::onCloseClicked));

            gridProgrammes = gcnew DataGridView();
            gridProgrammes->SetBounds(20, 275, 720, 265);
            gridProgrammes->ReadOnly = true;
            gridProgrammes->AllowUserToAddRows = false;
            gridProgrammes->RowHeadersVisible = false;
            gridProgrammes->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridProgrammes->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridProgrammes->CellClick += gcnew DataGridViewCellEventHandler(this, &frmProgrammes::onRowPicked);

            this->Controls->Add(makeLabel("Department:", 20));
            this->Controls->Add(makeLabel("Programme code:", 60));
            this->Controls->Add(makeLabel("Programme name:", 100));
            this->Controls->Add(makeLabel("Award type:", 140));
            this->Controls->Add(makeLabel("Credits to graduate:", 180));
            this->Controls->Add(comboDepartment);
            this->Controls->Add(inputProgrammeCode);
            this->Controls->Add(inputProgrammeName);
            this->Controls->Add(comboAwardType);
            this->Controls->Add(inputCredits);
            this->Controls->Add(buttonAddNew);
            this->Controls->Add(buttonSaveChanges);
            this->Controls->Add(buttonArchiveSelected);
            this->Controls->Add(buttonClose);
            this->Controls->Add(gridProgrammes);
        }

        // archived departments don't show up here because fetchAll leaves them out
        void loadDepartmentChoices()
        {
            comboDepartment->DisplayMember = "DepartmentName";
            comboDepartment->ValueMember = "DepartmentNo";
            comboDepartment->DataSource = departmentStore->fetchAll();
        }

        // the key and archive date columns stay hidden, the rest get plain headers
        void reloadGrid()
        {
            gridProgrammes->DataSource = nullptr;
            gridProgrammes->DataSource = store->fetchAll();
            if (gridProgrammes->Columns->Count > 0)
            {
                gridProgrammes->Columns["DepartmentNo"]->Visible = false;
                gridProgrammes->Columns["ArchivedOn"]->Visible = false;
                gridProgrammes->Columns["ProgrammeNo"]->HeaderText = "No";
                gridProgrammes->Columns["DepartmentName"]->HeaderText = "Department";
                gridProgrammes->Columns["ProgrammeCode"]->HeaderText = "Code";
                gridProgrammes->Columns["ProgrammeName"]->HeaderText = "Programme";
                gridProgrammes->Columns["AwardType"]->HeaderText = "Award";
                gridProgrammes->Columns["CreditsToGraduate"]->HeaderText = "Credits";
            }
            gridProgrammes->ClearSelection();
            selectedNo = 0;
            inputProgrammeCode->Clear();
            inputProgrammeName->Clear();
            comboAwardType->SelectedIndex = 0;
            inputCredits->Value = 120;
        }

        // the entity setters do the validation, so bad input throws from here
        Programme^ readFields()
        {
            if (comboDepartment->SelectedValue == nullptr)
                throw gcnew ArgumentException("Pick a department first. Add one under Academics if the list is empty.");
            Programme^ candidate = gcnew Programme();
            candidate->DepartmentNo = Convert::ToInt32(comboDepartment->SelectedValue);
            candidate->ProgrammeCode = inputProgrammeCode->Text;
            candidate->ProgrammeName = inputProgrammeName->Text;
            candidate->AwardType = comboAwardType->Text;
            candidate->CreditsToGraduate = Convert::ToInt32(inputCredits->Value);
            return candidate;
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That programme code or name already exists." : ex->Message;
            MessageBox::Show(notice, "Programmes");
        }

        // copies the clicked row into the boxes so it can be edited
        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            Programme^ picked = safe_cast<Programme^>(gridProgrammes->Rows[e->RowIndex]->DataBoundItem);
            selectedNo = picked->ProgrammeNo;
            comboDepartment->SelectedValue = picked->DepartmentNo;
            inputProgrammeCode->Text = picked->ProgrammeCode;
            inputProgrammeName->Text = picked->ProgrammeName;
            comboAwardType->Text = picked->AwardType;
            inputCredits->Value = System::Decimal(picked->CreditsToGraduate);
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                Programme^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "programmes", newNo, fresh->ProgrammeCode);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a programme from the list first.", "Programmes");
                return;
            }
            try
            {
                Programme^ edited = readFields();
                edited->ProgrammeNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "programmes", selectedNo, edited->ProgrammeCode);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        // asks first because the row leaves the list
        void onArchiveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a programme from the list first.", "Programmes");
                return;
            }
            if (MessageBox::Show("Archive this programme? It stays in the database but leaves the list.",
                "Programmes", MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                store->remove(selectedNo);
                AuditLogger::log("ARCHIVE", "programmes", selectedNo, inputProgrammeCode->Text);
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
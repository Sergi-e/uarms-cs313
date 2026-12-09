#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/LecturerRepository.h"
#include "../data/DepartmentRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"
#include "../services/ColumnChoices.h"
#include "../services/PhotoStore.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmLecturers : public Form
    {
    public:
        frmLecturers()
        {
            AccessGuard::require("Admin");
            store = gcnew LecturerRepository();
            departmentStore = gcnew DepartmentRepository();
            photoFileName = String::Empty;
            buildLayout();
            loadChoices();
            clearForm();
            reloadGrid();
        }

    private:
        IRepository<Lecturer^>^ store;
        IRepository<Department^>^ departmentStore;
        TextBox^ inputStaffCode;
        TextBox^ inputGivenName;
        TextBox^ inputMiddleNames;
        TextBox^ inputSurname;
        DateTimePicker^ pickerBornOn;
        ComboBox^ comboSex;
        TextBox^ inputNationality;
        TextBox^ inputEmail;
        TextBox^ inputPhone;
        TextBox^ inputHomeAddress;
        ComboBox^ comboDepartment;
        TextBox^ inputAcademicRank;
        TextBox^ inputQualification;
        DateTimePicker^ pickerHiredOn;
        ComboBox^ comboContract;
        TextBox^ inputSearch;
        PictureBox^ pictureLecturer;
        DataGridView^ gridLecturers;
        String^ photoFileName;
        int selectedNo;

        Label^ makeLabel(String^ caption, int left, int top)
        {
            Label^ label = gcnew Label();
            label->Text = caption;
            label->SetBounds(left, top + 3, 120, 22);
            return label;
        }

        TextBox^ makeInput(int left, int top, int width)
        {
            TextBox^ box = gcnew TextBox();
            box->SetBounds(left, top, width, 26);
            return box;
        }

        ComboBox^ makeCombo(int left, int top, int width)
        {
            ComboBox^ combo = gcnew ComboBox();
            combo->DropDownStyle = ComboBoxStyle::DropDownList;
            combo->SetBounds(left, top, width, 26);
            return combo;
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
            this->Text = "Lecturers";
            this->ClientSize = System::Drawing::Size(940, 720);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            inputGivenName = makeInput(145, 20, 250);
            inputMiddleNames = makeInput(145, 58, 250);
            inputSurname = makeInput(145, 96, 250);

            pickerBornOn = gcnew DateTimePicker();
            pickerBornOn->Format = DateTimePickerFormat::Short;
            pickerBornOn->MaxDate = DateTime::Today;
            pickerBornOn->SetBounds(145, 134, 140, 26);

            comboSex = makeCombo(145, 172, 140);
            inputNationality = makeInput(145, 210, 250);
            inputEmail = makeInput(145, 248, 250);
            inputPhone = makeInput(145, 286, 250);
            inputHomeAddress = makeInput(145, 324, 250);

            inputStaffCode = makeInput(545, 20, 140);
            inputStaffCode->ReadOnly = true;

            comboDepartment = makeCombo(545, 58, 220);
            inputAcademicRank = makeInput(545, 96, 220);
            inputQualification = makeInput(545, 134, 220);

            pickerHiredOn = gcnew DateTimePicker();
            pickerHiredOn->Format = DateTimePickerFormat::Short;
            pickerHiredOn->MaxDate = DateTime::Today;
            pickerHiredOn->SetBounds(545, 172, 140, 26);

            comboContract = makeCombo(545, 210, 160);

            pictureLecturer = gcnew PictureBox();
            pictureLecturer->SetBounds(785, 20, 135, 160);
            pictureLecturer->BorderStyle = BorderStyle::FixedSingle;
            pictureLecturer->SizeMode = PictureBoxSizeMode::Zoom;

            inputSearch = makeInput(90, 428, 300);

            gridLecturers = gcnew DataGridView();
            gridLecturers->SetBounds(20, 470, 900, 230);
            gridLecturers->ReadOnly = true;
            gridLecturers->AllowUserToAddRows = false;
            gridLecturers->RowHeadersVisible = false;
            gridLecturers->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridLecturers->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridLecturers->CellClick += gcnew DataGridViewCellEventHandler(this, &frmLecturers::onRowPicked);

            this->Controls->Add(makeLabel("Given name:", 20, 20));
            this->Controls->Add(makeLabel("Middle names:", 20, 58));
            this->Controls->Add(makeLabel("Surname:", 20, 96));
            this->Controls->Add(makeLabel("Born on:", 20, 134));
            this->Controls->Add(makeLabel("Sex:", 20, 172));
            this->Controls->Add(makeLabel("Nationality:", 20, 210));
            this->Controls->Add(makeLabel("Email address:", 20, 248));
            this->Controls->Add(makeLabel("Phone number:", 20, 286));
            this->Controls->Add(makeLabel("Home address:", 20, 324));
            this->Controls->Add(makeLabel("Staff code:", 420, 20));
            this->Controls->Add(makeLabel("Department:", 420, 58));
            this->Controls->Add(makeLabel("Academic rank:", 420, 96));
            this->Controls->Add(makeLabel("Qualification:", 420, 134));
            this->Controls->Add(makeLabel("Hired on:", 420, 172));
            this->Controls->Add(makeLabel("Contract:", 420, 210));
            this->Controls->Add(makeLabel("Search:", 20, 428));

            this->Controls->Add(inputGivenName);
            this->Controls->Add(inputMiddleNames);
            this->Controls->Add(inputSurname);
            this->Controls->Add(pickerBornOn);
            this->Controls->Add(comboSex);
            this->Controls->Add(inputNationality);
            this->Controls->Add(inputEmail);
            this->Controls->Add(inputPhone);
            this->Controls->Add(inputHomeAddress);
            this->Controls->Add(inputStaffCode);
            this->Controls->Add(comboDepartment);
            this->Controls->Add(inputAcademicRank);
            this->Controls->Add(inputQualification);
            this->Controls->Add(pickerHiredOn);
            this->Controls->Add(comboContract);
            this->Controls->Add(pictureLecturer);
            this->Controls->Add(inputSearch);
            this->Controls->Add(gridLecturers);

            this->Controls->Add(makeButton("Choose Photo", 785, 185, 135, gcnew EventHandler(this, &frmLecturers::onPhotoClicked)));
            this->Controls->Add(makeButton("Add New", 20, 372, 150, gcnew EventHandler(this, &frmLecturers::onAddClicked)));
            this->Controls->Add(makeButton("Save Changes", 185, 372, 150, gcnew EventHandler(this, &frmLecturers::onSaveClicked)));
            this->Controls->Add(makeButton("Delete Selected", 350, 372, 150, gcnew EventHandler(this, &frmLecturers::onDeleteClicked)));
            this->Controls->Add(makeButton("Clear Form", 515, 372, 150, gcnew EventHandler(this, &frmLecturers::onClearClicked)));
            this->Controls->Add(makeButton("Close", 680, 372, 150, gcnew EventHandler(this, &frmLecturers::onCloseClicked)));
            this->Controls->Add(makeButton("Search", 400, 425, 100, gcnew EventHandler(this, &frmLecturers::onSearchClicked)));
        }

        void loadChoices()
        {
            for each (String^ word in ColumnChoices::forColumn("people", "sex"))
                comboSex->Items->Add(word);
            for each (String^ word in ColumnChoices::forColumn("lecturers", "contract_type"))
                comboContract->Items->Add(word);
            for each (Department^ unit in departmentStore->fetchAll())
                comboDepartment->Items->Add(gcnew ListChoice(unit->DepartmentNo, unit->DepartmentName));
        }

        void firstChoice(ComboBox^ combo)
        {
            if (combo->Items->Count > 0)
                combo->SelectedIndex = 0;
        }

        void selectChoice(ComboBox^ combo, int key)
        {
            for each (Object^ item in combo->Items)
            {
                if (safe_cast<ListChoice^>(item)->Key == key)
                {
                    combo->SelectedItem = item;
                    return;
                }
            }
        }

        // old dates outside the picker would crash it
        void setDate(DateTimePicker^ picker, DateTime when)
        {
            if (DateTime::Compare(when, picker->MinDate) < 0 || DateTime::Compare(when, picker->MaxDate) > 0)
                when = DateTime::Today;
            picker->Value = when;
        }

        void showPhoto()
        {
            pictureLecturer->Image = PhotoStore::load(photoFileName);
        }

        void clearForm()
        {
            selectedNo = 0;
            photoFileName = String::Empty;
            inputStaffCode->Clear();
            inputGivenName->Clear();
            inputMiddleNames->Clear();
            inputSurname->Clear();
            pickerBornOn->Value = DateTime(1985, 1, 1);
            firstChoice(comboSex);
            inputNationality->Clear();
            inputEmail->Clear();
            inputPhone->Clear();
            inputHomeAddress->Clear();
            firstChoice(comboDepartment);
            inputAcademicRank->Clear();
            inputQualification->Clear();
            pickerHiredOn->Value = DateTime::Today;
            firstChoice(comboContract);
            showPhoto();
        }

        void reloadGrid()
        {
            gridLecturers->DataSource = nullptr;
            gridLecturers->DataSource = LecturerRepository::fetchRoster(inputSearch->Text);
            if (gridLecturers->Columns->Count > 0)
            {
                gridLecturers->Columns["PersonNo"]->Visible = false;
                gridLecturers->Columns["StaffCode"]->HeaderText = "Staff Code";
                gridLecturers->Columns["FullName"]->HeaderText = "Name";
                gridLecturers->Columns["DepartmentName"]->HeaderText = "Department";
                gridLecturers->Columns["AcademicRank"]->HeaderText = "Rank";
                gridLecturers->Columns["ContractType"]->HeaderText = "Contract";
            }
            gridLecturers->ClearSelection();
        }

        Lecturer^ readFields()
        {
            if (comboDepartment->SelectedItem == nullptr)
                throw gcnew ArgumentException("Pick a department first. Add one under Academics if the list is empty.");
            Lecturer^ candidate = gcnew Lecturer();
            candidate->GivenName = inputGivenName->Text;
            candidate->MiddleNames = inputMiddleNames->Text;
            candidate->Surname = inputSurname->Text;
            candidate->BornOn = pickerBornOn->Value.Date;
            candidate->Sex = comboSex->Text;
            candidate->Nationality = inputNationality->Text;
            candidate->EmailAddress = inputEmail->Text;
            candidate->PhoneNumber = inputPhone->Text;
            candidate->HomeAddress = inputHomeAddress->Text;
            candidate->PhotoFile = photoFileName;
            candidate->DepartmentNo = safe_cast<ListChoice^>(comboDepartment->SelectedItem)->Key;
            candidate->AcademicRank = inputAcademicRank->Text;
            candidate->HighestQualification = inputQualification->Text;
            candidate->HiredOn = pickerHiredOn->Value.Date;
            candidate->ContractType = comboContract->Text;
            return candidate;
        }

        void fillForm(Lecturer^ record)
        {
            selectedNo = record->PersonNo;
            photoFileName = record->PhotoFile == nullptr ? String::Empty : record->PhotoFile;
            inputStaffCode->Text = record->StaffCode;
            inputGivenName->Text = record->GivenName;
            inputMiddleNames->Text = record->MiddleNames;
            inputSurname->Text = record->Surname;
            setDate(pickerBornOn, record->BornOn);
            comboSex->Text = record->Sex;
            inputNationality->Text = record->Nationality;
            inputEmail->Text = record->EmailAddress;
            inputPhone->Text = record->PhoneNumber;
            inputHomeAddress->Text = record->HomeAddress;
            selectChoice(comboDepartment, record->DepartmentNo);
            inputAcademicRank->Text = record->AcademicRank;
            inputQualification->Text = record->HighestQualification;
            setDate(pickerHiredOn, record->HiredOn);
            comboContract->Text = record->ContractType;
            showPhoto();
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That email address already belongs to another person." : ex->Message;
            MessageBox::Show(notice, "Lecturers");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            LecturerLine^ line = safe_cast<LecturerLine^>(gridLecturers->Rows[e->RowIndex]->DataBoundItem);
            try
            {
                Lecturer^ record = store->fetchById(line->PersonNo);
                if (record != nullptr)
                    fillForm(record);
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onPhotoClicked(Object^ sender, EventArgs^ e)
        {
            OpenFileDialog^ chooser = gcnew OpenFileDialog();
            chooser->Filter = "Pictures|*.jpg;*.jpeg;*.png";
            if (chooser->ShowDialog() != System::Windows::Forms::DialogResult::OK)
                return;
            try
            {
                photoFileName = PhotoStore::saveCopy(chooser->FileName);
                showPhoto();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSearchClicked(Object^ sender, EventArgs^ e)
        {
            try { reloadGrid(); }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                Lecturer^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "lecturers", newNo, fresh->StaffCode);
                MessageBox::Show("Lecturer added. Staff code: " + fresh->StaffCode
                    + "\r\nUsername: " + safe_cast<LecturerRepository^>(store)->CreatedUsername
                    + "\r\nTemporary password: " + safe_cast<LecturerRepository^>(store)->TemporaryPassword
                    + "\r\n\r\nShare these credentials securely with the lecturer.",
                    "Lecturer Account Created", MessageBoxButtons::OK, MessageBoxIcon::Information);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a lecturer from the list first.", "Lecturers");
                return;
            }
            try
            {
                Lecturer^ edited = readFields();
                edited->PersonNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "lecturers", selectedNo, inputStaffCode->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a lecturer from the list first.", "Lecturers");
                return;
            }
            if (MessageBox::Show("Delete this lecturer record?", "Lecturers", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = inputStaffCode->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "lecturers", selectedNo, named);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex)
            {
                if (ex->Message->Contains("foreign key"))
                    MessageBox::Show("This lecturer is assigned to course sections, so the record can't be deleted. Reassign those sections first.", "Lecturers");
                else
                    showProblem(ex);
            }
        }

        void onClearClicked(Object^ sender, EventArgs^ e)
        {
            clearForm();
            gridLecturers->ClearSelection();
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

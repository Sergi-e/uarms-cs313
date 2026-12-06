#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/AdministrativeStaffRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"
#include "../services/ColumnChoices.h"
#include "../services/PhotoStore.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmAdministrativeStaff : public Form
    {
    public:
        frmAdministrativeStaff()
        {
            AccessGuard::require("Admin");
            store = gcnew AdministrativeStaffRepository();
            photoFileName = String::Empty;
            buildLayout();
            loadChoices();
            clearForm();
            reloadGrid();
        }

    private:
        IRepository<AdministrativeStaff^>^ store;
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
        TextBox^ inputJobTitle;
        DateTimePicker^ pickerHiredOn;
        TextBox^ inputSearch;
        PictureBox^ pictureStaff;
        DataGridView^ gridStaff;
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
            this->Text = "Administrative Staff";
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
            inputJobTitle = makeInput(545, 58, 220);

            pickerHiredOn = gcnew DateTimePicker();
            pickerHiredOn->Format = DateTimePickerFormat::Short;
            pickerHiredOn->MaxDate = DateTime::Today;
            pickerHiredOn->SetBounds(545, 96, 140, 26);

            pictureStaff = gcnew PictureBox();
            pictureStaff->SetBounds(785, 20, 135, 160);
            pictureStaff->BorderStyle = BorderStyle::FixedSingle;
            pictureStaff->SizeMode = PictureBoxSizeMode::Zoom;

            inputSearch = makeInput(90, 428, 300);

            gridStaff = gcnew DataGridView();
            gridStaff->SetBounds(20, 470, 900, 230);
            gridStaff->ReadOnly = true;
            gridStaff->AllowUserToAddRows = false;
            gridStaff->RowHeadersVisible = false;
            gridStaff->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridStaff->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridStaff->CellClick += gcnew DataGridViewCellEventHandler(this, &frmAdministrativeStaff::onRowPicked);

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
            this->Controls->Add(makeLabel("Job title:", 420, 58));
            this->Controls->Add(makeLabel("Hired on:", 420, 96));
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
            this->Controls->Add(inputJobTitle);
            this->Controls->Add(pickerHiredOn);
            this->Controls->Add(pictureStaff);
            this->Controls->Add(inputSearch);
            this->Controls->Add(gridStaff);

            this->Controls->Add(makeButton("Choose Photo", 785, 185, 135, gcnew EventHandler(this, &frmAdministrativeStaff::onPhotoClicked)));
            this->Controls->Add(makeButton("Add New", 20, 372, 150, gcnew EventHandler(this, &frmAdministrativeStaff::onAddClicked)));
            this->Controls->Add(makeButton("Save Changes", 185, 372, 150, gcnew EventHandler(this, &frmAdministrativeStaff::onSaveClicked)));
            this->Controls->Add(makeButton("Delete Selected", 350, 372, 150, gcnew EventHandler(this, &frmAdministrativeStaff::onDeleteClicked)));
            this->Controls->Add(makeButton("Clear Form", 515, 372, 150, gcnew EventHandler(this, &frmAdministrativeStaff::onClearClicked)));
            this->Controls->Add(makeButton("Close", 680, 372, 150, gcnew EventHandler(this, &frmAdministrativeStaff::onCloseClicked)));
            this->Controls->Add(makeButton("Search", 400, 425, 100, gcnew EventHandler(this, &frmAdministrativeStaff::onSearchClicked)));
        }

        // the sex list comes from the database so it can't drift from the schema
        void loadChoices()
        {
            for each (String^ word in ColumnChoices::forColumn("people", "sex"))
                comboSex->Items->Add(word);
        }

        void firstChoice(ComboBox^ combo)
        {
            if (combo->Items->Count > 0)
                combo->SelectedIndex = 0;
        }

        // a stored date outside the picker's range would throw, so it falls back to today
        void setDate(DateTimePicker^ picker, DateTime when)
        {
            if (DateTime::Compare(when, picker->MinDate) < 0 || DateTime::Compare(when, picker->MaxDate) > 0)
                when = DateTime::Today;
            picker->Value = when;
        }

        void showPhoto()
        {
            pictureStaff->Image = PhotoStore::load(photoFileName);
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
            inputJobTitle->Clear();
            pickerHiredOn->Value = DateTime::Today;
            showPhoto();
        }

        void reloadGrid()
        {
            gridStaff->DataSource = nullptr;
            gridStaff->DataSource = AdministrativeStaffRepository::fetchRoster(inputSearch->Text);
            if (gridStaff->Columns->Count > 0)
            {
                gridStaff->Columns["PersonNo"]->Visible = false;
                gridStaff->Columns["StaffCode"]->HeaderText = "Staff Code";
                gridStaff->Columns["FullName"]->HeaderText = "Name";
                gridStaff->Columns["JobTitle"]->HeaderText = "Job Title";
            }
            gridStaff->ClearSelection();
        }

        // the entity setters do the validation, so bad input throws from here
        AdministrativeStaff^ readFields()
        {
            AdministrativeStaff^ candidate = gcnew AdministrativeStaff();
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
            candidate->JobTitle = inputJobTitle->Text;
            candidate->HiredOn = pickerHiredOn->Value.Date;
            return candidate;
        }

        void fillForm(AdministrativeStaff^ record)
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
            inputJobTitle->Text = record->JobTitle;
            setDate(pickerHiredOn, record->HiredOn);
            showPhoto();
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That email address already belongs to another person." : ex->Message;
            MessageBox::Show(notice, "Administrative Staff");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            AdministrativeStaffLine^ line = safe_cast<AdministrativeStaffLine^>(gridStaff->Rows[e->RowIndex]->DataBoundItem);
            try
            {
                AdministrativeStaff^ record = store->fetchById(line->PersonNo);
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
                AdministrativeStaff^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "administrative_staff", newNo, fresh->StaffCode);
                MessageBox::Show("Staff member added. The staff code is " + fresh->StaffCode + ".", "Administrative Staff");
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a staff member from the list first.", "Administrative Staff");
                return;
            }
            try
            {
                AdministrativeStaff^ edited = readFields();
                edited->PersonNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "administrative_staff", selectedNo, inputStaffCode->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a staff member from the list first.", "Administrative Staff");
                return;
            }
            if (selectedNo == SessionContext::Holder->PersonNo)
            {
                MessageBox::Show("You can't delete the record you are signed in with.", "Administrative Staff");
                return;
            }
            if (MessageBox::Show("Delete this staff record?", "Administrative Staff", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = inputStaffCode->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "administrative_staff", selectedNo, named);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex)
            {
                if (ex->Message->Contains("foreign key"))
                    MessageBox::Show("This person has entries in the audit trail, so the record can't be deleted.", "Administrative Staff");
                else
                    showProblem(ex);
            }
        }

        void onClearClicked(Object^ sender, EventArgs^ e)
        {
            clearForm();
            gridStaff->ClearSelection();
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
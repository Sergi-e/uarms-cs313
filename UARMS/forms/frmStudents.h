#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/StudentRepository.h"
#include "../data/ProgrammeRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"
#include "../services/ColumnChoices.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmStudents : public Form
    {
    public:
        frmStudents()
        {
            AccessGuard::require("Admin");
            store = gcnew StudentRepository();
            programmeStore = gcnew ProgrammeRepository();
            photoFileName = String::Empty;
            buildLayout();
            loadChoices();
            clearForm();
            reloadGrid();
        }

    private:
        IRepository<Student^>^ store;
        IRepository<Programme^>^ programmeStore;
        TextBox^ inputIndexNumber;
        TextBox^ inputGivenName;
        TextBox^ inputMiddleNames;
        TextBox^ inputSurname;
        DateTimePicker^ pickerBornOn;
        ComboBox^ comboSex;
        TextBox^ inputNationality;
        TextBox^ inputEmail;
        TextBox^ inputPhone;
        TextBox^ inputHomeAddress;
        ComboBox^ comboProgramme;
        NumericUpDown^ inputIntakeYear;
        ComboBox^ comboLevel;
        ComboBox^ comboStanding;
        TextBox^ inputGuardianName;
        TextBox^ inputGuardianPhone;
        TextBox^ inputPreviousSchool;
        TextBox^ inputSearch;
        PictureBox^ pictureStudent;
        DataGridView^ gridStudents;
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
            this->Text = "Students";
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

            inputIndexNumber = makeInput(545, 20, 140);
            inputIndexNumber->ReadOnly = true;

            comboProgramme = makeCombo(545, 58, 220);

            inputIntakeYear = gcnew NumericUpDown();
            inputIntakeYear->Minimum = 2000;
            inputIntakeYear->Maximum = 2100;
            inputIntakeYear->SetBounds(545, 96, 100, 26);

            comboLevel = makeCombo(545, 134, 100);
            comboLevel->Items->AddRange(gcnew array<Object^>{ "100", "200", "300", "400" });

            comboStanding = makeCombo(545, 172, 160);
            inputGuardianName = makeInput(545, 210, 220);
            inputGuardianPhone = makeInput(545, 248, 220);
            inputPreviousSchool = makeInput(545, 286, 220);

            pictureStudent = gcnew PictureBox();
            pictureStudent->SetBounds(785, 20, 135, 160);
            pictureStudent->BorderStyle = BorderStyle::FixedSingle;
            pictureStudent->SizeMode = PictureBoxSizeMode::Zoom;

            inputSearch = makeInput(90, 428, 300);

            gridStudents = gcnew DataGridView();
            gridStudents->SetBounds(20, 470, 900, 230);
            gridStudents->ReadOnly = true;
            gridStudents->AllowUserToAddRows = false;
            gridStudents->RowHeadersVisible = false;
            gridStudents->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridStudents->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridStudents->CellClick += gcnew DataGridViewCellEventHandler(this, &frmStudents::onRowPicked);

            this->Controls->Add(makeLabel("Given name:", 20, 20));
            this->Controls->Add(makeLabel("Middle names:", 20, 58));
            this->Controls->Add(makeLabel("Surname:", 20, 96));
            this->Controls->Add(makeLabel("Born on:", 20, 134));
            this->Controls->Add(makeLabel("Sex:", 20, 172));
            this->Controls->Add(makeLabel("Nationality:", 20, 210));
            this->Controls->Add(makeLabel("Email address:", 20, 248));
            this->Controls->Add(makeLabel("Phone number:", 20, 286));
            this->Controls->Add(makeLabel("Home address:", 20, 324));
            this->Controls->Add(makeLabel("Index number:", 420, 20));
            this->Controls->Add(makeLabel("Programme:", 420, 58));
            this->Controls->Add(makeLabel("Intake year:", 420, 96));
            this->Controls->Add(makeLabel("Level:", 420, 134));
            this->Controls->Add(makeLabel("Standing:", 420, 172));
            this->Controls->Add(makeLabel("Guardian name:", 420, 210));
            this->Controls->Add(makeLabel("Guardian phone:", 420, 248));
            this->Controls->Add(makeLabel("Previous school:", 420, 286));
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
            this->Controls->Add(inputIndexNumber);
            this->Controls->Add(comboProgramme);
            this->Controls->Add(inputIntakeYear);
            this->Controls->Add(comboLevel);
            this->Controls->Add(comboStanding);
            this->Controls->Add(inputGuardianName);
            this->Controls->Add(inputGuardianPhone);
            this->Controls->Add(inputPreviousSchool);
            this->Controls->Add(pictureStudent);
            this->Controls->Add(inputSearch);
            this->Controls->Add(gridStudents);

            this->Controls->Add(makeButton("Choose Photo", 785, 185, 135, gcnew EventHandler(this, &frmStudents::onPhotoClicked)));
            this->Controls->Add(makeButton("Add New", 20, 372, 150, gcnew EventHandler(this, &frmStudents::onAddClicked)));
            this->Controls->Add(makeButton("Save Changes", 185, 372, 150, gcnew EventHandler(this, &frmStudents::onSaveClicked)));
            this->Controls->Add(makeButton("Delete Selected", 350, 372, 150, gcnew EventHandler(this, &frmStudents::onDeleteClicked)));
            this->Controls->Add(makeButton("Clear Form", 515, 372, 150, gcnew EventHandler(this, &frmStudents::onClearClicked)));
            this->Controls->Add(makeButton("Close", 680, 372, 150, gcnew EventHandler(this, &frmStudents::onCloseClicked)));
            this->Controls->Add(makeButton("Search", 400, 425, 100, gcnew EventHandler(this, &frmStudents::onSearchClicked)));
        }

        // sex and standing come from the database so the lists can't drift from the schema
        void loadChoices()
        {
            for each (String^ word in ColumnChoices::forColumn("people", "sex"))
                comboSex->Items->Add(word);
            for each (String^ word in ColumnChoices::forColumn("students", "standing"))
                comboStanding->Items->Add(word);
            for each (Programme^ course in programmeStore->fetchAll())
                comboProgramme->Items->Add(gcnew ListChoice(course->ProgrammeNo, course->ProgrammeName));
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

        void showPhoto(String^ fileName)
        {
            pictureStudent->Image = nullptr;
            if (String::IsNullOrEmpty(fileName)) return;
            String^ folder = System::IO::Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "photos");
            String^ fullPath = System::IO::Path::Combine(folder, fileName);
            if (!System::IO::File::Exists(fullPath)) return;
            // read the bytes first so the file isn't locked while it is on screen
            array<Byte>^ bytes = System::IO::File::ReadAllBytes(fullPath);
            pictureStudent->Image = System::Drawing::Image::FromStream(gcnew System::IO::MemoryStream(bytes));
        }

        void clearForm()
        {
            selectedNo = 0;
            photoFileName = String::Empty;
            inputIndexNumber->Clear();
            inputGivenName->Clear();
            inputMiddleNames->Clear();
            inputSurname->Clear();
            pickerBornOn->Value = DateTime(2005, 1, 1);
            firstChoice(comboSex);
            inputNationality->Clear();
            inputEmail->Clear();
            inputPhone->Clear();
            inputHomeAddress->Clear();
            firstChoice(comboProgramme);
            inputIntakeYear->Value = System::Decimal(DateTime::Today.Year);
            comboLevel->SelectedIndex = 0;
            firstChoice(comboStanding);
            inputGuardianName->Clear();
            inputGuardianPhone->Clear();
            inputPreviousSchool->Clear();
            showPhoto(String::Empty);
        }

        void reloadGrid()
        {
            gridStudents->DataSource = nullptr;
            gridStudents->DataSource = StudentRepository::fetchRoster(inputSearch->Text);
            if (gridStudents->Columns->Count > 0)
            {
                gridStudents->Columns["PersonNo"]->Visible = false;
                gridStudents->Columns["IndexNumber"]->HeaderText = "Index No";
                gridStudents->Columns["FullName"]->HeaderText = "Name";
                gridStudents->Columns["ProgrammeName"]->HeaderText = "Programme";
                gridStudents->Columns["CurrentLevel"]->HeaderText = "Level";
                gridStudents->Columns["Standing"]->HeaderText = "Standing";
            }
            gridStudents->ClearSelection();
        }

        // the entity setters do the validation, so bad input throws from here
        Student^ readFields()
        {
            if (comboProgramme->SelectedItem == nullptr)
                throw gcnew ArgumentException("Pick a programme first. Add one under Academics if the list is empty.");
            Student^ candidate = gcnew Student();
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
            candidate->ProgrammeNo = safe_cast<ListChoice^>(comboProgramme->SelectedItem)->Key;
            candidate->IntakeYear = Convert::ToInt32(inputIntakeYear->Value);
            candidate->CurrentLevel = Convert::ToInt32(comboLevel->Text);
            candidate->Standing = comboStanding->Text;
            candidate->GuardianName = inputGuardianName->Text;
            candidate->GuardianPhone = inputGuardianPhone->Text;
            candidate->PreviousSchool = inputPreviousSchool->Text;
            return candidate;
        }

        void fillForm(Student^ record)
        {
            selectedNo = record->PersonNo;
            photoFileName = record->PhotoFile == nullptr ? String::Empty : record->PhotoFile;
            inputIndexNumber->Text = record->IndexNumber;
            inputGivenName->Text = record->GivenName;
            inputMiddleNames->Text = record->MiddleNames;
            inputSurname->Text = record->Surname;
            pickerBornOn->Value = record->BornOn;
            comboSex->Text = record->Sex;
            inputNationality->Text = record->Nationality;
            inputEmail->Text = record->EmailAddress;
            inputPhone->Text = record->PhoneNumber;
            inputHomeAddress->Text = record->HomeAddress;
            selectChoice(comboProgramme, record->ProgrammeNo);
            inputIntakeYear->Value = System::Decimal(record->IntakeYear);
            comboLevel->Text = Convert::ToString(record->CurrentLevel);
            comboStanding->Text = record->Standing;
            inputGuardianName->Text = record->GuardianName;
            inputGuardianPhone->Text = record->GuardianPhone;
            inputPreviousSchool->Text = record->PreviousSchool;
            showPhoto(photoFileName);
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That email address already belongs to another person." : ex->Message;
            MessageBox::Show(notice, "Students");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            StudentLine^ line = safe_cast<StudentLine^>(gridStudents->Rows[e->RowIndex]->DataBoundItem);
            try
            {
                Student^ record = store->fetchById(line->PersonNo);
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
                String^ folder = System::IO::Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "photos");
                System::IO::Directory::CreateDirectory(folder);
                String^ storedName = Guid::NewGuid().ToString("N")
                    + System::IO::Path::GetExtension(chooser->FileName)->ToLowerInvariant();
                System::IO::File::Copy(chooser->FileName, System::IO::Path::Combine(folder, storedName));
                photoFileName = storedName;
                showPhoto(storedName);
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
                Student^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "students", newNo, fresh->IndexNumber);
                MessageBox::Show("Student added. The index number is " + fresh->IndexNumber + ".", "Students");
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a student from the list first.", "Students");
                return;
            }
            try
            {
                Student^ edited = readFields();
                edited->PersonNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "students", selectedNo, inputIndexNumber->Text);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a student from the list first.", "Students");
                return;
            }
            if (MessageBox::Show("Delete this student record?", "Students", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = inputIndexNumber->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "students", selectedNo, named);
                clearForm();
                reloadGrid();
            }
            catch (Exception^ ex)
            {
                if (ex->Message->Contains("foreign key"))
                    MessageBox::Show("This student already has registrations or grades, so the record can't be deleted.", "Students");
                else
                    showProblem(ex);
            }
        }

        void onClearClicked(Object^ sender, EventArgs^ e)
        {
            clearForm();
            gridStudents->ClearSelection();
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
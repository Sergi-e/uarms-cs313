#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/CourseRepository.h"
#include "../data/ProgrammeRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Globalization;
    using namespace System::Windows::Forms;

    public ref class frmCourses : public Form
    {
    public:
        frmCourses()
        {
            AccessGuard::require("Admin");
            store = gcnew CourseRepository();
            programmeStore = gcnew ProgrammeRepository();
            buildLayout();
            loadProgrammeChoices();
            reloadGrid();
        }

    private:
        IRepository<Course^>^ store;
        IRepository<Programme^>^ programmeStore;
        ComboBox^ comboProgramme;
        TextBox^ inputCourseCode;
        TextBox^ inputCourseTitle;
        ComboBox^ comboUnits;
        ComboBox^ comboLevel;
        DataGridView^ gridCourses;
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
            this->Text = "Courses";
            this->ClientSize = System::Drawing::Size(760, 560);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            comboProgramme = gcnew ComboBox();
            comboProgramme->DropDownStyle = ComboBoxStyle::DropDownList;
            comboProgramme->SetBounds(170, 20, 420, 26);

            inputCourseCode = gcnew TextBox();
            inputCourseCode->SetBounds(170, 60, 160, 26);

            inputCourseTitle = gcnew TextBox();
            inputCourseTitle->SetBounds(170, 100, 420, 26);

            comboUnits = gcnew ComboBox();
            comboUnits->DropDownStyle = ComboBoxStyle::DropDownList;
            comboUnits->Items->AddRange(gcnew array<Object^>{ "0.5", "1" });
            comboUnits->SelectedIndex = 1;
            comboUnits->SetBounds(170, 140, 100, 26);

            comboLevel = gcnew ComboBox();
            comboLevel->DropDownStyle = ComboBoxStyle::DropDownList;
            comboLevel->Items->AddRange(gcnew array<Object^>{ "100", "200", "300", "400" });
            comboLevel->SelectedIndex = 0;
            comboLevel->SetBounds(170, 180, 100, 26);

            buttonAddNew = makeButton("Add New", 20, gcnew EventHandler(this, &frmCourses::onAddClicked));
            buttonSaveChanges = makeButton("Save Changes", 185, gcnew EventHandler(this, &frmCourses::onSaveClicked));
            buttonArchiveSelected = makeButton("Archive Selected", 350, gcnew EventHandler(this, &frmCourses::onArchiveClicked));
            buttonClose = makeButton("Close", 515, gcnew EventHandler(this, &frmCourses::onCloseClicked));

            gridCourses = gcnew DataGridView();
            gridCourses->SetBounds(20, 275, 720, 265);
            gridCourses->ReadOnly = true;
            gridCourses->AllowUserToAddRows = false;
            gridCourses->RowHeadersVisible = false;
            gridCourses->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridCourses->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridCourses->CellClick += gcnew DataGridViewCellEventHandler(this, &frmCourses::onRowPicked);

            this->Controls->Add(makeLabel("Programme:", 20));
            this->Controls->Add(makeLabel("Course code:", 60));
            this->Controls->Add(makeLabel("Course title:", 100));
            this->Controls->Add(makeLabel("Units:", 140));
            this->Controls->Add(makeLabel("Study level:", 180));
            this->Controls->Add(comboProgramme);
            this->Controls->Add(inputCourseCode);
            this->Controls->Add(inputCourseTitle);
            this->Controls->Add(comboUnits);
            this->Controls->Add(comboLevel);
            this->Controls->Add(buttonAddNew);
            this->Controls->Add(buttonSaveChanges);
            this->Controls->Add(buttonArchiveSelected);
            this->Controls->Add(buttonClose);
            this->Controls->Add(gridCourses);
        }

        void loadProgrammeChoices()
        {
            comboProgramme->DisplayMember = "ProgrammeName";
            comboProgramme->ValueMember = "ProgrammeNo";
            comboProgramme->DataSource = programmeStore->fetchAll();
        }

        void reloadGrid()
        {
            gridCourses->DataSource = nullptr;
            gridCourses->DataSource = store->fetchAll();
            if (gridCourses->Columns->Count > 0)
            {
                gridCourses->Columns["ProgrammeNo"]->Visible = false;
                gridCourses->Columns["ArchivedOn"]->Visible = false;
                gridCourses->Columns["CourseNo"]->HeaderText = "No";
                gridCourses->Columns["ProgrammeName"]->HeaderText = "Programme";
                gridCourses->Columns["CourseCode"]->HeaderText = "Code";
                gridCourses->Columns["CourseTitle"]->HeaderText = "Title";
                gridCourses->Columns["CreditHours"]->HeaderText = "Units";
                gridCourses->Columns["StudyLevel"]->HeaderText = "Level";
            }
            gridCourses->ClearSelection();
            selectedNo = 0;
            inputCourseCode->Clear();
            inputCourseTitle->Clear();
            comboUnits->SelectedIndex = 1;
            comboLevel->SelectedIndex = 0;
        }

        // the entity setters do the validation, so bad input throws from here
        Course^ readFields()
        {
            if (comboProgramme->SelectedValue == nullptr)
                throw gcnew ArgumentException("Pick a programme first. Add one under Academics if the list is empty.");
            Course^ candidate = gcnew Course();
            candidate->ProgrammeNo = Convert::ToInt32(comboProgramme->SelectedValue);
            candidate->CourseCode = inputCourseCode->Text;
            candidate->CourseTitle = inputCourseTitle->Text;
            candidate->CreditHours = Double::Parse(comboUnits->Text, CultureInfo::InvariantCulture);
            candidate->StudyLevel = Convert::ToInt32(comboLevel->Text);
            return candidate;
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That course code already exists." : ex->Message;
            MessageBox::Show(notice, "Courses");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            Course^ picked = safe_cast<Course^>(gridCourses->Rows[e->RowIndex]->DataBoundItem);
            selectedNo = picked->CourseNo;
            comboProgramme->SelectedValue = picked->ProgrammeNo;
            inputCourseCode->Text = picked->CourseCode;
            inputCourseTitle->Text = picked->CourseTitle;
            comboUnits->Text = Convert::ToString(picked->CreditHours, CultureInfo::InvariantCulture);
            comboLevel->Text = Convert::ToString(picked->StudyLevel);
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                Course^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "courses", newNo, fresh->CourseCode);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a course from the list first.", "Courses");
                return;
            }
            try
            {
                Course^ edited = readFields();
                edited->CourseNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "courses", selectedNo, edited->CourseCode);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onArchiveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a course from the list first.", "Courses");
                return;
            }
            if (MessageBox::Show("Archive this course? Past results keep working, but it leaves the list.",
                "Courses", MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                store->remove(selectedNo);
                AuditLogger::log("ARCHIVE", "courses", selectedNo, inputCourseCode->Text);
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
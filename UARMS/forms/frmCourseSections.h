#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/CourseSectionRepository.h"
#include "../data/CourseRepository.h"
#include "../data/AcademicTermRepository.h"
#include "../data/LecturerRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmCourseSections : public Form
    {
    public:
        frmCourseSections()
        {
            AccessGuard::require("Admin");
            store = gcnew CourseSectionRepository();
            courseStore = gcnew CourseRepository();
            termStore = gcnew AcademicTermRepository();
            buildLayout();
            loadChoices();
            reloadGrid();
        }

    private:
        IRepository<CourseSection^>^ store;
        IRepository<Course^>^ courseStore;
        IRepository<AcademicTerm^>^ termStore;
        ComboBox^ comboCourse;
        ComboBox^ comboTerm;
        ComboBox^ comboLecturer;
        NumericUpDown^ inputSeatLimit;
        DataGridView^ gridSections;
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
            button->SetBounds(left, 185, 150, 32);
            button->Click += handler;
            return button;
        }

        ComboBox^ makeCombo(int top, int width)
        {
            ComboBox^ combo = gcnew ComboBox();
            combo->DropDownStyle = ComboBoxStyle::DropDownList;
            combo->SetBounds(170, top, width, 26);
            return combo;
        }

        void buildLayout()
        {
            this->Text = "Course Sections";
            this->ClientSize = System::Drawing::Size(760, 560);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            comboCourse = makeCombo(20, 520);
            comboTerm = makeCombo(60, 260);
            comboLecturer = makeCombo(100, 360);

            inputSeatLimit = gcnew NumericUpDown();
            inputSeatLimit->Minimum = 1;
            inputSeatLimit->Maximum = 300;
            inputSeatLimit->Value = 60;
            inputSeatLimit->SetBounds(170, 140, 80, 26);

            buttonAddNew = makeButton("Add New", 20, gcnew EventHandler(this, &frmCourseSections::onAddClicked));
            buttonSaveChanges = makeButton("Save Changes", 185, gcnew EventHandler(this, &frmCourseSections::onSaveClicked));
            buttonDeleteSelected = makeButton("Delete Selected", 350, gcnew EventHandler(this, &frmCourseSections::onDeleteClicked));
            buttonClose = makeButton("Close", 515, gcnew EventHandler(this, &frmCourseSections::onCloseClicked));

            gridSections = gcnew DataGridView();
            gridSections->SetBounds(20, 235, 720, 305);
            gridSections->ReadOnly = true;
            gridSections->AllowUserToAddRows = false;
            gridSections->RowHeadersVisible = false;
            gridSections->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridSections->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridSections->CellClick += gcnew DataGridViewCellEventHandler(this, &frmCourseSections::onRowPicked);

            this->Controls->Add(makeLabel("Course:", 20));
            this->Controls->Add(makeLabel("Term:", 60));
            this->Controls->Add(makeLabel("Lecturer:", 100));
            this->Controls->Add(makeLabel("Seat limit:", 140));
            this->Controls->Add(comboCourse);
            this->Controls->Add(comboTerm);
            this->Controls->Add(comboLecturer);
            this->Controls->Add(inputSeatLimit);
            this->Controls->Add(buttonAddNew);
            this->Controls->Add(buttonSaveChanges);
            this->Controls->Add(buttonDeleteSelected);
            this->Controls->Add(buttonClose);
            this->Controls->Add(gridSections);
        }

        void loadChoices()
        {
            for each (Course^ subject in courseStore->fetchAll())
                comboCourse->Items->Add(gcnew ListChoice(subject->CourseNo, subject->CourseCode + ": " + subject->CourseTitle));

            for each (AcademicTerm^ period in termStore->fetchAll())
                comboTerm->Items->Add(gcnew ListChoice(period->TermNo, period->displayName()));

            for each (Lecturer^ teacher in LecturerRepository::fetchAllLecturers())
                comboLecturer->Items->Add(gcnew ListChoice(teacher->PersonNo, teacher->fullName() + " (" + teacher->StaffCode + ")"));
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

        int keyOf(ComboBox^ combo)
        {
            if (combo->SelectedItem == nullptr)
                throw gcnew ArgumentException("Pick a course, a term and a lecturer first.");
            return safe_cast<ListChoice^>(combo->SelectedItem)->Key;
        }

        void reloadGrid()
        {
            gridSections->DataSource = nullptr;
            gridSections->DataSource = store->fetchAll();
            if (gridSections->Columns->Count > 0)
            {
                gridSections->Columns["CourseNo"]->Visible = false;
                gridSections->Columns["TermNo"]->Visible = false;
                gridSections->Columns["LecturerNo"]->Visible = false;
                gridSections->Columns["SectionNo"]->HeaderText = "No";
                gridSections->Columns["CourseCode"]->HeaderText = "Code";
                gridSections->Columns["CourseTitle"]->HeaderText = "Course";
                gridSections->Columns["AcademicYear"]->HeaderText = "Year";
                gridSections->Columns["TermLabel"]->HeaderText = "Term";
                gridSections->Columns["LecturerName"]->HeaderText = "Lecturer";
                gridSections->Columns["SeatLimit"]->HeaderText = "Seats";
            }
            gridSections->ClearSelection();
            selectedNo = 0;
            firstChoice(comboCourse);
            firstChoice(comboTerm);
            firstChoice(comboLecturer);
            inputSeatLimit->Value = 60;
        }

        // the entity setter checks the seat limit, so bad input throws from here
        CourseSection^ readFields()
        {
            CourseSection^ candidate = gcnew CourseSection();
            candidate->CourseNo = keyOf(comboCourse);
            candidate->TermNo = keyOf(comboTerm);
            candidate->LecturerNo = keyOf(comboLecturer);
            candidate->SeatLimit = Convert::ToInt32(inputSeatLimit->Value);
            return candidate;
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That course already has a section in that term." : ex->Message;
            MessageBox::Show(notice, "Course Sections");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            CourseSection^ picked = safe_cast<CourseSection^>(gridSections->Rows[e->RowIndex]->DataBoundItem);
            selectedNo = picked->SectionNo;
            selectChoice(comboCourse, picked->CourseNo);
            selectChoice(comboTerm, picked->TermNo);
            selectChoice(comboLecturer, picked->LecturerNo);
            inputSeatLimit->Value = System::Decimal(picked->SeatLimit);
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                CourseSection^ fresh = readFields();
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "course_sections", newNo, comboCourse->Text + " | " + comboTerm->Text);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a section from the list first.", "Course Sections");
                return;
            }
            try
            {
                CourseSection^ edited = readFields();
                edited->SectionNo = selectedNo;
                store->update(edited);
                AuditLogger::log("UPDATE", "course_sections", selectedNo, comboCourse->Text + " | " + comboTerm->Text);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onDeleteClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a section from the list first.", "Course Sections");
                return;
            }
            if (MessageBox::Show("Delete this section?", "Course Sections", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ named = comboCourse->Text + " | " + comboTerm->Text;
                store->remove(selectedNo);
                AuditLogger::log("DELETE", "course_sections", selectedNo, named);
                reloadGrid();
            }
            catch (Exception^ ex)
            {
                if (ex->Message->Contains("foreign key"))
                    MessageBox::Show("Students are already registered in this section, so it can't be deleted.", "Course Sections");
                else
                    showProblem(ex);
            }
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
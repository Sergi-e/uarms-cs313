#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/GradeRepository.h"
#include "../data/CourseSectionRepository.h"
#include "../services/GradeService.h"
#include "../services/AccessGuard.h"
#include "../services/SessionContext.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmGradeEntry : public Form
    {
    public:
        frmGradeEntry()
        {
            AccessGuard::require("Lecturer");
            sectionStore = gcnew CourseSectionRepository();
            selectedRegistration = 0;
            buildLayout();
            loadSections();
        }

    private:
        CourseSectionRepository^ sectionStore;
        ComboBox^ comboSection;
        DataGridView^ gridGrades;
        TextBox^ inputScore;
        int selectedRegistration;

        Button^ makeButton(String^ caption, int left, EventHandler^ handler)
        {
            Button^ button = gcnew Button();
            button->Text = caption;
            button->SetBounds(left, 455, 170, 32);
            button->Click += handler;
            return button;
        }

        void buildLayout()
        {
            this->Text = "Enter Grades";
            this->ClientSize = System::Drawing::Size(900, 510);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            Label^ labelSection = gcnew Label();
            labelSection->Text = "Section:";
            labelSection->SetBounds(20, 23, 70, 22);

            comboSection = gcnew ComboBox();
            comboSection->DropDownStyle = ComboBoxStyle::DropDownList;
            comboSection->SetBounds(95, 20, 780, 26);
            comboSection->SelectedIndexChanged += gcnew EventHandler(this, &frmGradeEntry::onSectionChanged);

            gridGrades = gcnew DataGridView();
            gridGrades->SetBounds(20, 65, 860, 370);
            gridGrades->ReadOnly = true;
            gridGrades->AllowUserToAddRows = false;
            gridGrades->RowHeadersVisible = false;
            gridGrades->MultiSelect = false;
            gridGrades->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridGrades->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridGrades->CellClick += gcnew DataGridViewCellEventHandler(this, &frmGradeEntry::onRowPicked);

            Label^ labelScore = gcnew Label();
            labelScore->Text = "Score (0 to 100):";
            labelScore->SetBounds(20, 462, 120, 22);

            inputScore = gcnew TextBox();
            inputScore->SetBounds(145, 459, 80, 26);

            this->Controls->Add(labelSection);
            this->Controls->Add(comboSection);
            this->Controls->Add(gridGrades);
            this->Controls->Add(labelScore);
            this->Controls->Add(inputScore);
            this->Controls->Add(makeButton("Save Score", 245, gcnew EventHandler(this, &frmGradeEntry::onSaveClicked)));
            this->Controls->Add(makeButton("Submit Section", 430, gcnew EventHandler(this, &frmGradeEntry::onSubmitClicked)));
            this->Controls->Add(makeButton("Close", 710, gcnew EventHandler(this, &frmGradeEntry::onCloseClicked)));
        }

        void loadSections()
        {
            for each (CourseSection^ offering in sectionStore->fetchByLecturer(SessionContext::Holder->PersonNo))
                comboSection->Items->Add(gcnew ListChoice(offering->SectionNo,
                    offering->CourseCode + ": " + offering->CourseTitle + " (" + offering->AcademicYear + " " + offering->TermLabel + ")"));
            if (comboSection->Items->Count > 0)
                comboSection->SelectedIndex = 0;
        }

        void reloadGrid()
        {
            gridGrades->DataSource = nullptr;
            selectedRegistration = 0;
            inputScore->Clear();
            if (comboSection->SelectedItem == nullptr) return;

            gridGrades->DataSource = GradeRepository::fetchSectionGrades(safe_cast<ListChoice^>(comboSection->SelectedItem)->Key);
            if (gridGrades->Columns->Count > 0)
            {
                gridGrades->Columns["RegistrationNo"]->Visible = false;
                gridGrades->Columns["EntryNo"]->Visible = false;
                gridGrades->Columns["CourseCode"]->Visible = false;
                gridGrades->Columns["TermName"]->Visible = false;
                gridGrades->Columns["IndexNumber"]->HeaderText = "Index No";
                gridGrades->Columns["StudentName"]->HeaderText = "Student";
                gridGrades->Columns["ScoreText"]->HeaderText = "Score";
                gridGrades->Columns["LetterText"]->HeaderText = "Grade";
                gridGrades->Columns["StateText"]->HeaderText = "Status";
            }
            gridGrades->ClearSelection();
        }

        void onSectionChanged(Object^ sender, EventArgs^ e)
        {
            try { reloadGrid(); }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Enter Grades"); }
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            GradeLine^ line = safe_cast<GradeLine^>(gridGrades->Rows[e->RowIndex]->DataBoundItem);
            selectedRegistration = line->RegistrationNo;
            inputScore->Text = line->ScoreText;
        }

        void onSaveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedRegistration == 0)
            {
                MessageBox::Show("Pick a student from the list first.", "Enter Grades");
                return;
            }
            try
            {
                String^ notice = String::Empty;
                GradeService::saveScore(selectedRegistration, inputScore->Text, notice);
                MessageBox::Show(notice, "Enter Grades");
                reloadGrid();
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Enter Grades"); }
        }

        // asks first, submitted scores lock
        void onSubmitClicked(Object^ sender, EventArgs^ e)
        {
            if (comboSection->SelectedItem == nullptr)
            {
                MessageBox::Show("Pick a section first.", "Enter Grades");
                return;
            }
            if (MessageBox::Show("Submit every draft score in this section? You can't change them afterwards.",
                "Enter Grades", MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                String^ notice = String::Empty;
                GradeService::submitSection(safe_cast<ListChoice^>(comboSection->SelectedItem)->Key, notice);
                MessageBox::Show(notice, "Enter Grades");
                reloadGrid();
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Enter Grades"); }
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

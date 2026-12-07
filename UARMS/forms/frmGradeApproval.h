#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/GradeRepository.h"
#include "../services/GradeService.h"
#include "../services/AccessGuard.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmGradeApproval : public Form
    {
    public:
        frmGradeApproval()
        {
            AccessGuard::require("Admin");
            buildLayout();
            reloadGrid();
        }

    private:
        DataGridView^ gridSubmitted;

        Button^ makeButton(String^ caption, int left, EventHandler^ handler)
        {
            Button^ button = gcnew Button();
            button->Text = caption;
            button->SetBounds(left, 465, 170, 32);
            button->Click += handler;
            return button;
        }

        void buildLayout()
        {
            this->Text = "Approve Grades";
            this->ClientSize = System::Drawing::Size(900, 515);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            Label^ heading = gcnew Label();
            heading->Text = "Scores submitted by lecturers and waiting for approval";
            heading->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
            heading->SetBounds(20, 15, 700, 24);

            gridSubmitted = gcnew DataGridView();
            gridSubmitted->SetBounds(20, 50, 860, 395);
            gridSubmitted->ReadOnly = true;
            gridSubmitted->AllowUserToAddRows = false;
            gridSubmitted->RowHeadersVisible = false;
            gridSubmitted->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridSubmitted->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

            this->Controls->Add(heading);
            this->Controls->Add(gridSubmitted);
            this->Controls->Add(makeButton("Approve Selected", 20, gcnew EventHandler(this, &frmGradeApproval::onApproveSelected)));
            this->Controls->Add(makeButton("Approve All Listed", 210, gcnew EventHandler(this, &frmGradeApproval::onApproveAll)));
            this->Controls->Add(makeButton("Close", 710, gcnew EventHandler(this, &frmGradeApproval::onCloseClicked)));
        }

        void reloadGrid()
        {
            gridSubmitted->DataSource = nullptr;
            gridSubmitted->DataSource = GradeRepository::fetchSubmitted();
            if (gridSubmitted->Columns->Count > 0)
            {
                gridSubmitted->Columns["RegistrationNo"]->Visible = false;
                gridSubmitted->Columns["EntryNo"]->Visible = false;
                gridSubmitted->Columns["StateText"]->Visible = false;
                gridSubmitted->Columns["IndexNumber"]->HeaderText = "Index No";
                gridSubmitted->Columns["StudentName"]->HeaderText = "Student";
                gridSubmitted->Columns["CourseCode"]->HeaderText = "Course";
                gridSubmitted->Columns["TermName"]->HeaderText = "Term";
                gridSubmitted->Columns["ScoreText"]->HeaderText = "Score";
                gridSubmitted->Columns["LetterText"]->HeaderText = "Grade";
            }
            gridSubmitted->ClearSelection();
        }

        void approve(List<int>^ entryNos)
        {
            try
            {
                String^ notice = String::Empty;
                GradeService::approveEntries(entryNos, notice);
                MessageBox::Show(notice, "Approve Grades");
                reloadGrid();
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Approve Grades"); }
        }

        void onApproveSelected(Object^ sender, EventArgs^ e)
        {
            if (gridSubmitted->SelectedRows->Count == 0)
            {
                MessageBox::Show("Pick a row first.", "Approve Grades");
                return;
            }
            List<int>^ picked = gcnew List<int>();
            picked->Add(safe_cast<GradeLine^>(gridSubmitted->SelectedRows[0]->DataBoundItem)->EntryNo);
            approve(picked);
        }

        void onApproveAll(Object^ sender, EventArgs^ e)
        {
            List<int>^ everyone = gcnew List<int>();
            for each (DataGridViewRow^ row in gridSubmitted->Rows)
                everyone->Add(safe_cast<GradeLine^>(row->DataBoundItem)->EntryNo);
            if (everyone->Count == 0)
            {
                MessageBox::Show("Nothing is waiting for approval.", "Approve Grades");
                return;
            }
            if (MessageBox::Show("Approve every score in the list?", "Approve Grades", MessageBoxButtons::YesNo)
                != System::Windows::Forms::DialogResult::Yes)
                return;
            approve(everyone);
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

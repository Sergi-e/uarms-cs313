#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/CourseSectionRepository.h"
#include "../services/AccessGuard.h"
#include "../services/SessionContext.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmMySections : public Form
    {
    public:
        frmMySections()
        {
            AccessGuard::require("Lecturer");
            buildLayout();
        }

    private:
        void buildLayout()
        {
            this->Text = "My Sections";
            this->ClientSize = System::Drawing::Size(800, 440);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            DataGridView^ grid = gcnew DataGridView();
            grid->SetBounds(20, 20, 760, 350);
            grid->ReadOnly = true;
            grid->AllowUserToAddRows = false;
            grid->RowHeadersVisible = false;
            grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            CourseSectionRepository^ store = gcnew CourseSectionRepository();
            grid->DataSource = store->fetchByLecturer(SessionContext::Holder->PersonNo);
            if (grid->Columns->Count > 0)
            {
                grid->Columns["SectionNo"]->Visible = false;
                grid->Columns["CourseNo"]->Visible = false;
                grid->Columns["TermNo"]->Visible = false;
                grid->Columns["LecturerNo"]->Visible = false;
                grid->Columns["LecturerName"]->Visible = false;
                grid->Columns["CourseCode"]->HeaderText = "Code";
                grid->Columns["CourseTitle"]->HeaderText = "Course";
                grid->Columns["AcademicYear"]->HeaderText = "Year";
                grid->Columns["TermLabel"]->HeaderText = "Term";
                grid->Columns["SeatLimit"]->HeaderText = "Seats";
            }
            grid->ClearSelection();

            Button^ buttonClose = gcnew Button();
            buttonClose->Text = "Close";
            buttonClose->SetBounds(610, 385, 170, 32);
            buttonClose->Click += gcnew EventHandler(this, &frmMySections::onCloseClicked);

            this->Controls->Add(grid);
            this->Controls->Add(buttonClose);
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

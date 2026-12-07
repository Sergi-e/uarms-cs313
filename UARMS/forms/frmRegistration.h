#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/RegistrationRepository.h"
#include "../services/RegistrationService.h"
#include "../services/AccessGuard.h"
#include "../services/SessionContext.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmRegistration : public Form
    {
    public:
        frmRegistration()
        {
            AccessGuard::require("Student");
            studentNo = SessionContext::Holder->PersonNo;
            buildLayout();
            reloadGrids();
        }

    private:
        int studentNo;
        DataGridView^ gridOfferings;
        DataGridView^ gridMine;

        DataGridView^ makeGrid(int top, int height)
        {
            DataGridView^ grid = gcnew DataGridView();
            grid->SetBounds(20, top, 860, height);
            grid->ReadOnly = true;
            grid->AllowUserToAddRows = false;
            grid->RowHeadersVisible = false;
            grid->MultiSelect = false;
            grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            return grid;
        }

        Button^ makeButton(String^ caption, int left, int top, EventHandler^ handler)
        {
            Button^ button = gcnew Button();
            button->Text = caption;
            button->SetBounds(left, top, 170, 32);
            button->Click += handler;
            return button;
        }

        Label^ makeHeading(String^ caption, int top)
        {
            Label^ label = gcnew Label();
            label->Text = caption;
            label->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
            label->SetBounds(20, top, 600, 24);
            return label;
        }

        void buildLayout()
        {
            this->Text = "Register for Courses";
            this->ClientSize = System::Drawing::Size(900, 650);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            gridOfferings = makeGrid(45, 210);
            gridMine = makeGrid(335, 210);

            this->Controls->Add(makeHeading("Courses open for registration", 15));
            this->Controls->Add(gridOfferings);
            this->Controls->Add(makeButton("Register", 20, 265, gcnew EventHandler(this, &frmRegistration::onRegisterClicked)));
            this->Controls->Add(makeHeading("My registrations", 305));
            this->Controls->Add(gridMine);
            this->Controls->Add(makeButton("Drop Selected", 20, 560, gcnew EventHandler(this, &frmRegistration::onDropClicked)));
            this->Controls->Add(makeButton("Close", 710, 560, gcnew EventHandler(this, &frmRegistration::onCloseClicked)));
        }

        void hideColumn(DataGridView^ grid, String^ name)
        {
            grid->Columns[name]->Visible = false;
        }

        void reloadGrids()
        {
            gridOfferings->DataSource = nullptr;
            gridOfferings->DataSource = RegistrationRepository::fetchOpenOfferings(studentNo);
            if (gridOfferings->Columns->Count > 0)
            {
                hideColumn(gridOfferings, "Key");
                hideColumn(gridOfferings, "Status");
                gridOfferings->Columns["CourseCode"]->HeaderText = "Code";
                gridOfferings->Columns["CourseTitle"]->HeaderText = "Course";
                gridOfferings->Columns["TermName"]->HeaderText = "Term";
                gridOfferings->Columns["LecturerName"]->HeaderText = "Lecturer";
                gridOfferings->Columns["SeatsLeft"]->HeaderText = "Seats left";
            }
            gridOfferings->ClearSelection();

            gridMine->DataSource = nullptr;
            gridMine->DataSource = RegistrationRepository::fetchMyRegistrations(studentNo);
            if (gridMine->Columns->Count > 0)
            {
                hideColumn(gridMine, "Key");
                hideColumn(gridMine, "SeatsLeft");
                gridMine->Columns["CourseCode"]->HeaderText = "Code";
                gridMine->Columns["CourseTitle"]->HeaderText = "Course";
                gridMine->Columns["TermName"]->HeaderText = "Term";
                gridMine->Columns["LecturerName"]->HeaderText = "Lecturer";
            }
            gridMine->ClearSelection();
        }

        RegistrationLine^ pickedLine(DataGridView^ grid)
        {
            if (grid->SelectedRows->Count == 0) return nullptr;
            return safe_cast<RegistrationLine^>(grid->SelectedRows[0]->DataBoundItem);
        }

        void onRegisterClicked(Object^ sender, EventArgs^ e)
        {
            RegistrationLine^ line = pickedLine(gridOfferings);
            if (line == nullptr)
            {
                MessageBox::Show("Pick a course from the top list first.", "Registration");
                return;
            }
            try
            {
                String^ notice = String::Empty;
                RegistrationService::enrol(studentNo, line->Key, notice);
                MessageBox::Show(notice, "Registration");
                reloadGrids();
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Registration"); }
        }

        void onDropClicked(Object^ sender, EventArgs^ e)
        {
            RegistrationLine^ line = pickedLine(gridMine);
            if (line == nullptr)
            {
                MessageBox::Show("Pick a course from the bottom list first.", "Registration");
                return;
            }
            try
            {
                String^ notice = String::Empty;
                RegistrationService::withdraw(studentNo, line->Key, notice);
                MessageBox::Show(notice, "Registration");
                reloadGrids();
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, "Registration"); }
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

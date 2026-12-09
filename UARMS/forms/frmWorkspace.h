#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../services/SessionContext.h"
#include "../services/WindowTheme.h"
#include "ScreenCatalog.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    // the menus depend on the role. entries without a screen yet show a placeholder
    public ref class frmWorkspace : public Form
    {
    public:
        property bool SignOutRequested;

        frmWorkspace()
        {
            SignOutRequested = false;
            prepareWindow();
            String^ roleText = SessionContext::AccessRole;
            if (roleText == "Admin") buildAdminMenus();
            else if (roleText == "Lecturer") buildLecturerMenus();
            else buildStudentMenus();
            buildAccountMenu();
            buildWelcome();
            this->Load += gcnew EventHandler(this, &frmWorkspace::onWorkspaceLoaded);
        }

    private:
        MenuStrip^ topMenu;
        StatusStrip^ footerBar;
        ToolStripStatusLabel^ labelSignedInAs;
        Panel^ welcomePanel;
        Panel^ welcomeCard;
        Form^ welcomeWindow;

        void prepareWindow()
        {
            this->Text = "UARMS - Academic Record Management";
            this->IsMdiContainer = true;
            this->WindowState = FormWindowState::Maximized;
            this->BackColor = Color::FromArgb(239, 244, 248);

            topMenu = gcnew MenuStrip();
            footerBar = gcnew StatusStrip();
            labelSignedInAs = gcnew ToolStripStatusLabel();
            labelSignedInAs->Text = "Signed in: " + SessionContext::Holder->fullName()
                + " | " + SessionContext::Holder->describeRole();
            labelSignedInAs->ForeColor = Color::FromArgb(67, 81, 96);
            footerBar->BackColor = Color::White;
            topMenu->BackColor = Color::White;
            topMenu->ForeColor = Color::FromArgb(32, 53, 73);
            topMenu->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f);
            footerBar->Items->Add(labelSignedInAs);

            this->Controls->Add(footerBar);
            this->Controls->Add(topMenu);
            this->MainMenuStrip = topMenu;
            this->FormClosing += gcnew FormClosingEventHandler(this, &frmWorkspace::onWindowClosing);
        }

        Button^ makeHomeAction(String^ caption)
        {
            Button^ action = gcnew Button();
            action->Text = caption;
            action->SetBounds(28, 155 + (welcomeCard->Controls->Count - 3) * 48, 690, 38);
            action->TextAlign = ContentAlignment::MiddleLeft;
            action->FlatStyle = FlatStyle::Flat;
            action->FlatAppearance->BorderColor = Color::FromArgb(218, 226, 234);
            action->BackColor = Color::White;
            action->ForeColor = Color::FromArgb(25, 68, 83);
            action->Cursor = Cursors::Hand;
            action->Click += gcnew EventHandler(this, &frmWorkspace::onHomeActionClicked);
            welcomeCard->Controls->Add(action);
            return action;
        }

        void buildWelcome()
        {
            welcomePanel = gcnew Panel();
            welcomePanel->Dock = DockStyle::Fill;
            welcomePanel->BackColor = Color::FromArgb(239, 244, 248);

            welcomeCard = gcnew Panel();
            welcomeCard->Size = System::Drawing::Size(760, 330);
            welcomeCard->BackColor = Color::White;
            welcomeCard->BorderStyle = BorderStyle::FixedSingle;

            Label^ eyebrow = gcnew Label();
            eyebrow->Text = "UNIVERSITY ACADEMIC RECORD MANAGEMENT";
            eyebrow->ForeColor = Color::FromArgb(15, 91, 110);
            eyebrow->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f, FontStyle::Bold);
            eyebrow->SetBounds(28, 24, 690, 24);

            Label^ heading = gcnew Label();
            heading->Text = "Welcome, " + SessionContext::Holder->GivenName;
            heading->ForeColor = Color::FromArgb(27, 45, 62);
            heading->Font = gcnew System::Drawing::Font("Segoe UI", 22.0f, FontStyle::Bold);
            heading->SetBounds(28, 52, 690, 44);

            Label^ description = gcnew Label();
            description->Text = "Choose a workspace to continue. Your access is tailored to your role.";
            description->ForeColor = Color::FromArgb(95, 109, 123);
            description->SetBounds(30, 105, 690, 30);

            welcomeCard->Controls->Add(eyebrow);
            welcomeCard->Controls->Add(heading);
            welcomeCard->Controls->Add(description);

            if (SessionContext::AccessRole == "Admin")
            {
                makeHomeAction("Students");
                makeHomeAction("Lecturers");
                makeHomeAction("Approve Grades");
            }
            else if (SessionContext::AccessRole == "Lecturer")
            {
                makeHomeAction("My Sections");
                makeHomeAction("Enter Grades");
                makeHomeAction("Submit Grades for Approval");
            }
            else
            {
                makeHomeAction("Register for Courses");
                makeHomeAction("My Results");
                makeHomeAction("My Transcript");
            }

            welcomePanel->Controls->Add(welcomeCard);
            welcomePanel->Resize += gcnew EventHandler(this, &frmWorkspace::onWelcomeResized);
        }

        void onWorkspaceLoaded(Object^ sender, EventArgs^ e)
        {
            welcomeWindow = gcnew Form();
            welcomeWindow->Text = "Welcome";
            welcomeWindow->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            welcomeWindow->ShowInTaskbar = false;
            welcomeWindow->MdiParent = this;
            welcomePanel->Dock = DockStyle::Fill;
            welcomeWindow->Controls->Add(welcomePanel);
            welcomeWindow->WindowState = FormWindowState::Maximized;
            welcomeWindow->Show();
            welcomeWindow->Activate();
        }

        void onWelcomeResized(Object^ sender, EventArgs^ e)
        {
            welcomeCard->Location = Point(
                Math::Max(24, (welcomePanel->ClientSize.Width - welcomeCard->Width) / 2),
                Math::Max(24, (welcomePanel->ClientSize.Height - welcomeCard->Height) / 2));
        }

        void onHomeActionClicked(Object^ sender, EventArgs^ e)
        {
            Button^ action = safe_cast<Button^>(sender);
            ScreenCatalog::tryOpen(action->Text, this);
        }

        ToolStripMenuItem^ addMenu(String^ caption)
        {
            ToolStripMenuItem^ menu = gcnew ToolStripMenuItem(caption);
            topMenu->Items->Add(menu);
            return menu;
        }

        void addEntry(ToolStripMenuItem^ menu, String^ caption)
        {
            ToolStripMenuItem^ entry = gcnew ToolStripMenuItem(caption);
            entry->Click += gcnew EventHandler(this, &frmWorkspace::onEntryClicked);
            menu->DropDownItems->Add(entry);
        }

        void buildAdminMenus()
        {
            ToolStripMenuItem^ records = addMenu("Records");
            addEntry(records, "Students");
            addEntry(records, "Lecturers");
            addEntry(records, "Administrative Staff");
            addEntry(records, "Fees");

            ToolStripMenuItem^ academics = addMenu("Academics");
            addEntry(academics, "Departments");
            addEntry(academics, "Programmes");
            addEntry(academics, "Courses");
            addEntry(academics, "Academic Terms");
            addEntry(academics, "Course Sections");

            ToolStripMenuItem^ gradeDesk = addMenu("Grades");
            addEntry(gradeDesk, "Approve Grades");

            ToolStripMenuItem^ reports = addMenu("Reports");
            addEntry(reports, "Transcripts");
            addEntry(reports, "Graduation List");
        }

        void buildLecturerMenus()
        {
            ToolStripMenuItem^ teaching = addMenu("Teaching");
            addEntry(teaching, "My Sections");

            ToolStripMenuItem^ gradeDesk = addMenu("Grades");
            addEntry(gradeDesk, "Enter Grades");
            addEntry(gradeDesk, "Submit Grades for Approval");
        }

        void buildStudentMenus()
        {
            ToolStripMenuItem^ registration = addMenu("Registration");
            addEntry(registration, "Register for Courses");

            ToolStripMenuItem^ results = addMenu("Results");
            addEntry(results, "My Results");
            addEntry(results, "My Transcript");
        }

        void buildAccountMenu()
        {
            ToolStripMenuItem^ account = addMenu("Account");
            ToolStripMenuItem^ signOut = gcnew ToolStripMenuItem("Sign Out");
            signOut->Click += gcnew EventHandler(this, &frmWorkspace::onSignOutClicked);
            account->DropDownItems->Add(signOut);

            ToolStripMenuItem^ leave = gcnew ToolStripMenuItem("Exit");
            leave->Click += gcnew EventHandler(this, &frmWorkspace::onExitClicked);
            account->DropDownItems->Add(leave);
        }

        // screens are registered in ScreenCatalog
        void onEntryClicked(Object^ sender, EventArgs^ e)
        {
            ToolStripMenuItem^ entry = safe_cast<ToolStripMenuItem^>(sender);
            if (ScreenCatalog::tryOpen(entry->Text, this))
                return;
            MessageBox::Show("This screen is not available for this account.", "UARMS");
        }

        void onSignOutClicked(Object^ sender, EventArgs^ e)
        {
            SignOutRequested = true;
            SessionContext::end();
            this->Close();
        }

        void onExitClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }

        void onWindowClosing(Object^ sender, FormClosingEventArgs^ e)
        {
            // signing out also closes this window, no point asking "Exit?" then
            if (SignOutRequested) return;
            if (MessageBox::Show("Exit UARMS?", "Confirm exit", MessageBoxButtons::YesNo,
                MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
                e->Cancel = true;
        }
    };
}

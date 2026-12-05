#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../services/SessionContext.h"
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
        }

    private:
        MenuStrip^ topMenu;
        StatusStrip^ footerBar;
        ToolStripStatusLabel^ labelSignedInAs;

        void prepareWindow()
        {
            this->Text = "UARMS - Academic Record Management";
            this->IsMdiContainer = true;
            this->WindowState = FormWindowState::Maximized;

            topMenu = gcnew MenuStrip();
            footerBar = gcnew StatusStrip();
            labelSignedInAs = gcnew ToolStripStatusLabel();
            labelSignedInAs->Text = "Signed in: " + SessionContext::Holder->fullName()
                + " | " + SessionContext::Holder->describeRole();
            footerBar->Items->Add(labelSignedInAs);

            this->Controls->Add(footerBar);
            this->Controls->Add(topMenu);
            this->MainMenuStrip = topMenu;
            this->FormClosing += gcnew FormClosingEventHandler(this, &frmWorkspace::onWindowClosing);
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
            MessageBox::Show(entry->Text + " opens here in the next build step.", "Coming soon");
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
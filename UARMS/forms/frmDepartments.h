#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/DepartmentRepository.h"
#include "../services/AccessGuard.h"
#include "../services/AuditLogger.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmDepartments : public Form
    {
    public:
        frmDepartments()
        {
            AccessGuard::require("Admin");
            store = gcnew DepartmentRepository();
            buildLayout();
            reloadGrid();
        }

    private:
        // typed as the interface on purpose, the form doesn't care which repository it gets
        IRepository<Department^>^ store;
        TextBox^ inputDepartmentName;
        DataGridView^ gridDepartments;
        Button^ buttonAddNew;
        Button^ buttonRenameSelected;
        Button^ buttonArchiveSelected;
        Button^ buttonClose;
        int selectedNo;

        void buildLayout()
        {
            this->Text = "Departments";
            this->ClientSize = System::Drawing::Size(560, 420);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            Label^ labelName = gcnew Label();
            labelName->Text = "Department name:";
            labelName->SetBounds(20, 22, 125, 22);

            inputDepartmentName = gcnew TextBox();
            inputDepartmentName->SetBounds(150, 19, 390, 26);

            buttonAddNew = gcnew Button();
            buttonAddNew->Text = "Add New";
            buttonAddNew->SetBounds(20, 60, 120, 32);
            buttonAddNew->Click += gcnew EventHandler(this, &frmDepartments::onAddClicked);

            buttonRenameSelected = gcnew Button();
            buttonRenameSelected->Text = "Rename Selected";
            buttonRenameSelected->SetBounds(150, 60, 130, 32);
            buttonRenameSelected->Click += gcnew EventHandler(this, &frmDepartments::onRenameClicked);

            buttonArchiveSelected = gcnew Button();
            buttonArchiveSelected->Text = "Archive Selected";
            buttonArchiveSelected->SetBounds(290, 60, 130, 32);
            buttonArchiveSelected->Click += gcnew EventHandler(this, &frmDepartments::onArchiveClicked);

            buttonClose = gcnew Button();
            buttonClose->Text = "Close";
            buttonClose->SetBounds(430, 60, 110, 32);
            buttonClose->Click += gcnew EventHandler(this, &frmDepartments::onCloseClicked);

            gridDepartments = gcnew DataGridView();
            gridDepartments->SetBounds(20, 110, 520, 290);
            gridDepartments->ReadOnly = true;
            gridDepartments->AllowUserToAddRows = false;
            gridDepartments->RowHeadersVisible = false;
            gridDepartments->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridDepartments->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridDepartments->CellClick += gcnew DataGridViewCellEventHandler(this, &frmDepartments::onRowPicked);

            this->Controls->Add(labelName);
            this->Controls->Add(inputDepartmentName);
            this->Controls->Add(buttonAddNew);
            this->Controls->Add(buttonRenameSelected);
            this->Controls->Add(buttonArchiveSelected);
            this->Controls->Add(buttonClose);
            this->Controls->Add(gridDepartments);
        }

        void reloadGrid()
        {
            gridDepartments->DataSource = nullptr;
            gridDepartments->DataSource = store->fetchAll();
            if (gridDepartments->Columns->Contains("ArchivedOn"))
                gridDepartments->Columns["ArchivedOn"]->Visible = false;
            gridDepartments->ClearSelection();
            selectedNo = 0;
            inputDepartmentName->Clear();
        }

        void showProblem(Exception^ ex)
        {
            String^ notice = ex->Message->Contains("Duplicate") ? "That department already exists." : ex->Message;
            MessageBox::Show(notice, "Departments");
        }

        void onRowPicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex < 0) return;
            Department^ picked = safe_cast<Department^>(gridDepartments->Rows[e->RowIndex]->DataBoundItem);
            selectedNo = picked->DepartmentNo;
            inputDepartmentName->Text = picked->DepartmentName;
        }

        void onAddClicked(Object^ sender, EventArgs^ e)
        {
            try
            {
                Department^ fresh = gcnew Department();
                fresh->DepartmentName = inputDepartmentName->Text;
                int newNo = store->insert(fresh);
                AuditLogger::log("INSERT", "departments", newNo, fresh->DepartmentName);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onRenameClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a department from the list first.", "Departments");
                return;
            }
            try
            {
                Department^ edited = gcnew Department();
                edited->DepartmentNo = selectedNo;
                edited->DepartmentName = inputDepartmentName->Text;
                store->update(edited);
                AuditLogger::log("UPDATE", "departments", selectedNo, edited->DepartmentName);
                reloadGrid();
            }
            catch (Exception^ ex) { showProblem(ex); }
        }

        void onArchiveClicked(Object^ sender, EventArgs^ e)
        {
            if (selectedNo == 0)
            {
                MessageBox::Show("Pick a department from the list first.", "Departments");
                return;
            }
            if (MessageBox::Show("Archive this department? It stays in the database but leaves the list.",
                "Departments", MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes)
                return;
            try
            {
                store->remove(selectedNo);
                AuditLogger::log("ARCHIVE", "departments", selectedNo, inputDepartmentName->Text);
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
#pragma once
#using <System.dll>
#using <System.Data.dll>
#using <System.Xml.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../data/ReportRepository.h"
#include "../data/StudentRepository.h"
#include "../services/AccessGuard.h"
#include "../services/SessionContext.h"
#include "ListChoice.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class frmReports : public Form
    {
    public:
        frmReports(String^ reportMode)
        {
            mode = reportMode;
            if (mode == "My Results" || mode == "My Transcript")
                AccessGuard::require("Student");
            else
                AccessGuard::require("Admin");
            buildLayout();

            if (mode == "Graduation List")
                showGraduationList();
            else if (mode == "Transcripts")
                loadStudentChoices();
            else
                showForStudent(SessionContext::Holder->PersonNo, safe_cast<Student^>(SessionContext::Holder)->IndexNumber);
        }

    private:
        String^ mode;
        ComboBox^ comboStudent;
        ComboBox^ comboClassYear;
        DataGridView^ gridMain;
        DataGridView^ gridSummary;
        Label^ labelSummary;
        DataTable^ mainTable;

        DataGridView^ makeGrid(int top, int height)
        {
            DataGridView^ grid = gcnew DataGridView();
            grid->SetBounds(20, top, 900, height);
            grid->ReadOnly = true;
            grid->AllowUserToAddRows = false;
            grid->RowHeadersVisible = false;
            grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            return grid;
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
            this->Text = mode;
            this->ClientSize = System::Drawing::Size(940, 580);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            Label^ heading = gcnew Label();
            heading->Text = mode;
            heading->Font = gcnew System::Drawing::Font("Segoe UI", 12.0f, FontStyle::Bold);
            heading->SetBounds(20, 12, 500, 28);

            gridMain = makeGrid(90, 300);

            labelSummary = gcnew Label();
            labelSummary->Text = "Summary";
            labelSummary->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
            labelSummary->SetBounds(20, 398, 300, 24);

            gridSummary = makeGrid(424, 90);

            this->Controls->Add(heading);
            this->Controls->Add(gridMain);
            this->Controls->Add(labelSummary);
            this->Controls->Add(gridSummary);
            this->Controls->Add(makeButton("Export to CSV", 20, 532, 170, gcnew EventHandler(this, &frmReports::onExportClicked)));
            this->Controls->Add(makeButton("Close", 750, 532, 170, gcnew EventHandler(this, &frmReports::onCloseClicked)));

            if (mode == "Transcripts")
            {
                Label^ labelStudent = gcnew Label();
                labelStudent->Text = "Student:";
                labelStudent->SetBounds(20, 55, 70, 22);
                comboStudent = gcnew ComboBox();
                comboStudent->DropDownStyle = ComboBoxStyle::DropDownList;
                comboStudent->SetBounds(95, 52, 450, 26);
                this->Controls->Add(labelStudent);
                this->Controls->Add(comboStudent);
                this->Controls->Add(makeButton("Show", 560, 48, 100, gcnew EventHandler(this, &frmReports::onShowClicked)));
            }

            if (mode == "Graduation List")
            {
                Label^ labelYear = gcnew Label();
                labelYear->Text = "Class of:";
                labelYear->SetBounds(20, 55, 70, 22);
                comboClassYear = gcnew ComboBox();
                comboClassYear->DropDownStyle = ComboBoxStyle::DropDownList;
                comboClassYear->SetBounds(95, 52, 160, 26);
                comboClassYear->SelectedIndexChanged += gcnew EventHandler(this, &frmReports::onClassYearChanged);
                this->Controls->Add(labelYear);
                this->Controls->Add(comboClassYear);
            }

            if (mode == "Graduation List" || mode == "My Results")
            {
                labelSummary->Visible = false;
                gridSummary->Visible = false;
            }
        }

        // nicer headers from the column names
        void bindGrid(DataGridView^ grid, DataTable^ table)
        {
            grid->DataSource = nullptr;
            grid->DataSource = table;
            for each (DataGridViewColumn^ column in grid->Columns)
            {
                String^ words = column->Name->Replace("_", " ");
                if (words->Length > 0)
                    column->HeaderText = words->Substring(0, 1)->ToUpperInvariant() + words->Substring(1);
            }
            grid->ClearSelection();
        }

        void loadStudentChoices()
        {
            try
            {
                for each (StudentLine^ line in StudentRepository::fetchRoster(String::Empty))
                    comboStudent->Items->Add(gcnew ListChoice(line->PersonNo, line->IndexNumber + ": " + line->FullName));
                if (comboStudent->Items->Count > 0)
                    comboStudent->SelectedIndex = 0;
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, mode); }
        }

        // only years that have graduates
        void showGraduationList()
        {
            try
            {
                mainTable = ReportRepository::graduationList();
                bindGrid(gridMain, mainTable);

                List<String^>^ years = gcnew List<String^>();
                for each (DataRow^ row in mainTable->Rows)
                {
                    String^ year = Convert::ToString(row["class_of"]);
                    if (!years->Contains(year))
                        years->Add(year);
                }
                years->Sort();

                comboClassYear->Items->Add("All years");
                for each (String^ year in years)
                    comboClassYear->Items->Add(year);
                comboClassYear->SelectedIndex = 0;
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, mode); }
        }

        void showForStudent(int personNo, String^ indexNumber)
        {
            try
            {
                String^ viewName = "v_transcript_lines";
                if (mode == "My Results")
                    viewName = "v_approved_results";
                mainTable = ReportRepository::forStudent(viewName, personNo, indexNumber);
                bindGrid(gridMain, mainTable);
                if (gridSummary->Visible)
                    bindGrid(gridSummary, ReportRepository::forStudent("v_student_standing", personNo, indexNumber));
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, mode); }
        }

        String^ csvCell(String^ text)
        {
            return "\"" + text->Replace("\"", "\"\"") + "\"";
        }

        void onClassYearChanged(Object^ sender, EventArgs^ e)
        {
            if (mainTable == nullptr) return;
            String^ picked = comboClassYear->Text;
            if (picked == "All years")
                mainTable->DefaultView->RowFilter = String::Empty;
            else
                mainTable->DefaultView->RowFilter = "class_of = '" + picked + "'";
        }

        void onShowClicked(Object^ sender, EventArgs^ e)
        {
            if (comboStudent->SelectedItem == nullptr)
            {
                MessageBox::Show("Pick a student first.", mode);
                return;
            }
            int personNo = safe_cast<ListChoice^>(comboStudent->SelectedItem)->Key;
            Student^ chosen = StudentRepository::fetchStudent(personNo);
            if (chosen != nullptr)
                showForStudent(personNo, chosen->IndexNumber);
        }

        void onExportClicked(Object^ sender, EventArgs^ e)
        {
            if (mainTable == nullptr)
            {
                MessageBox::Show("There is nothing to export yet.", mode);
                return;
            }
            SaveFileDialog^ chooser = gcnew SaveFileDialog();
            chooser->Filter = "CSV files|*.csv";
            chooser->FileName = mode->Replace(" ", "_") + ".csv";
            if (chooser->ShowDialog() != System::Windows::Forms::DialogResult::OK)
                return;
            try
            {
                System::Text::StringBuilder^ text = gcnew System::Text::StringBuilder();
                for each (DataColumn^ column in mainTable->Columns)
                    text->Append(csvCell(column->ColumnName))->Append(",");
                text->AppendLine();
                for each (DataRowView^ rowView in mainTable->DefaultView)
                {
                    for each (DataColumn^ column in mainTable->Columns)
                        text->Append(csvCell(Convert::ToString(rowView->Row[column])))->Append(",");
                    text->AppendLine();
                }
                System::IO::File::WriteAllText(chooser->FileName, text->ToString(), System::Text::Encoding::UTF8);
                MessageBox::Show("Saved.", mode);
            }
            catch (Exception^ ex) { MessageBox::Show(ex->Message, mode); }
        }

        void onCloseClicked(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}

#pragma once

namespace UarmsCore {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class WindowTheme abstract sealed
    {
    private:
        static void styleControl(Control^ control)
        {
            Button^ action = dynamic_cast<Button^>(control);
            DataGridView^ grid = dynamic_cast<DataGridView^>(control);
            TextBox^ input = dynamic_cast<TextBox^>(control);
            ComboBox^ choice = dynamic_cast<ComboBox^>(control);
            Label^ caption = dynamic_cast<Label^>(control);

            control->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f);
            if (caption != nullptr)
                caption->ForeColor = Color::FromArgb(58, 72, 89);

            if (input != nullptr || choice != nullptr)
            {
                control->BackColor = Color::White;
                control->ForeColor = Color::FromArgb(28, 40, 54);
            }

            if (action != nullptr)
            {
                action->FlatStyle = FlatStyle::Flat;
                action->FlatAppearance->BorderColor = Color::FromArgb(207, 218, 229);
                action->BackColor = Color::White;
                action->ForeColor = Color::FromArgb(32, 53, 73);
                action->Cursor = Cursors::Hand;
                if (action->Text->Contains("Add") || action->Text->Contains("Save")
                    || action->Text->Contains("Register") || action->Text->Contains("Approve"))
                {
                    action->BackColor = Color::FromArgb(15, 91, 110);
                    action->ForeColor = Color::White;
                    action->FlatAppearance->BorderSize = 0;
                }
            }

            if (grid != nullptr)
            {
                grid->BackgroundColor = Color::White;
                grid->BorderStyle = BorderStyle::None;
                grid->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
                grid->GridColor = Color::FromArgb(231, 236, 241);
                grid->EnableHeadersVisualStyles = false;
                grid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
                grid->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(235, 241, 246);
                grid->ColumnHeadersDefaultCellStyle->ForeColor = Color::FromArgb(42, 58, 74);
                grid->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f, FontStyle::Bold);
                grid->DefaultCellStyle->ForeColor = Color::FromArgb(40, 52, 65);
                grid->DefaultCellStyle->SelectionBackColor = Color::FromArgb(213, 235, 239);
                grid->DefaultCellStyle->SelectionForeColor = Color::FromArgb(24, 51, 62);
                grid->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(248, 250, 252);
                grid->RowTemplate->Height = 30;
                grid->ColumnHeadersHeight = 36;
            }

            for each (Control^ child in control->Controls)
                styleControl(child);
        }

    public:
        static void apply(Form^ screen)
        {
            screen->BackColor = Color::FromArgb(246, 248, 251);
            screen->ForeColor = Color::FromArgb(34, 47, 61);
            screen->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f);
            styleControl(screen);
        }
    };
}

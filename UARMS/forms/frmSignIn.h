#pragma once
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "../services/SignInService.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    // built in code with no designer file, so teammates can't get merge conflicts on it
    public ref class frmSignIn : public Form
    {
    public:
        frmSignIn() { buildLayout(); }

    private:
        TextBox^ inputUsername;
        TextBox^ inputPassword;
        Button^ buttonSignIn;
        Button^ buttonLeave;
        Label^ labelNotice;

        void buildLayout()
        {
            this->Text = "UARMS - Sign In";
            this->ClientSize = System::Drawing::Size(380, 270);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(245, 247, 250);

            Label^ heading = gcnew Label();
            heading->Text = "UARMS Sign In";
            heading->Font = gcnew System::Drawing::Font("Segoe UI", 16.0f, FontStyle::Bold);
            heading->TextAlign = ContentAlignment::MiddleCenter;
            heading->SetBounds(20, 15, 340, 40);

            Label^ labelUsername = gcnew Label();
            labelUsername->Text = "Username:";
            labelUsername->SetBounds(30, 83, 90, 24);

            Label^ labelPassword = gcnew Label();
            labelPassword->Text = "Password:";
            labelPassword->SetBounds(30, 123, 90, 24);

            inputUsername = gcnew TextBox();
            inputUsername->SetBounds(130, 80, 210, 26);

            inputPassword = gcnew TextBox();
            inputPassword->UseSystemPasswordChar = true;
            inputPassword->SetBounds(130, 120, 210, 26);

            labelNotice = gcnew Label();
            labelNotice->ForeColor = Color::Firebrick;
            labelNotice->SetBounds(30, 155, 320, 36);

            buttonSignIn = gcnew Button();
            buttonSignIn->Text = "Sign In";
            buttonSignIn->SetBounds(60, 205, 120, 36);
            buttonSignIn->Click += gcnew EventHandler(this, &frmSignIn::onSignInClicked);

            buttonLeave = gcnew Button();
            buttonLeave->Text = "Cancel";
            buttonLeave->SetBounds(200, 205, 120, 36);
            buttonLeave->Click += gcnew EventHandler(this, &frmSignIn::onLeaveClicked);

            this->Controls->Add(heading);
            this->Controls->Add(labelUsername);
            this->Controls->Add(labelPassword);
            this->Controls->Add(inputUsername);
            this->Controls->Add(inputPassword);
            this->Controls->Add(labelNotice);
            this->Controls->Add(buttonSignIn);
            this->Controls->Add(buttonLeave);
            this->AcceptButton = buttonSignIn;
            this->CancelButton = buttonLeave;
        }

        void onSignInClicked(Object^ sender, EventArgs^ e)
        {
            String^ notice = String::Empty;
            try
            {
                if (SignInService::trySignIn(inputUsername->Text, inputPassword->Text, notice))
                {
                    this->DialogResult = System::Windows::Forms::DialogResult::OK;
                    this->Close();
                }
                else
                {
                    labelNotice->Text = notice;
                    inputPassword->Clear();
                    inputPassword->Focus();
                }
            }
            catch (Exception^ ex)
            {
                labelNotice->Text = "Could not reach the database: " + ex->Message;
            }
        }

        void onLeaveClicked(Object^ sender, EventArgs^ e)
        {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };
}
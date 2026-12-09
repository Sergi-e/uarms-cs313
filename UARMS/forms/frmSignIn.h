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
            this->ClientSize = System::Drawing::Size(760, 480);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(245, 247, 250);

            Panel^ brandPanel = gcnew Panel();
            brandPanel->BackColor = Color::FromArgb(20, 52, 72);
            brandPanel->SetBounds(0, 0, 270, 480);

            Label^ brandMark = gcnew Label();
            brandMark->Text = "U";
            brandMark->ForeColor = Color::White;
            brandMark->BackColor = Color::FromArgb(15, 91, 110);
            brandMark->Font = gcnew System::Drawing::Font("Segoe UI", 30.0f, FontStyle::Bold);
            brandMark->TextAlign = ContentAlignment::MiddleCenter;
            brandMark->SetBounds(32, 55, 68, 68);

            Label^ brandTitle = gcnew Label();
            brandTitle->Text = "UARMS";
            brandTitle->ForeColor = Color::White;
            brandTitle->Font = gcnew System::Drawing::Font("Segoe UI", 19.0f, FontStyle::Bold);
            brandTitle->SetBounds(32, 146, 210, 38);

            Label^ brandDescription = gcnew Label();
            brandDescription->Text = "Academic records,\nconnected and secure.";
            brandDescription->ForeColor = Color::FromArgb(207, 221, 232);
            brandDescription->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f);
            brandDescription->SetBounds(34, 190, 205, 58);
            brandPanel->Controls->Add(brandMark);
            brandPanel->Controls->Add(brandTitle);
            brandPanel->Controls->Add(brandDescription);

            Label^ heading = gcnew Label();
            heading->Text = "UARMS Sign In";
            heading->Font = gcnew System::Drawing::Font("Segoe UI", 21.0f, FontStyle::Bold);
            heading->ForeColor = Color::FromArgb(27, 45, 62);
            heading->SetBounds(320, 55, 380, 42);

            Label^ labelWelcome = gcnew Label();
            labelWelcome->Text = "Sign in with your university account to continue.";
            labelWelcome->ForeColor = Color::FromArgb(95, 109, 123);
            labelWelcome->SetBounds(322, 101, 390, 26);

            Label^ labelUsername = gcnew Label();
            labelUsername->Text = "Username:";
            labelUsername->SetBounds(322, 157, 110, 24);

            Label^ labelPassword = gcnew Label();
            labelPassword->Text = "Password:";
            labelPassword->SetBounds(322, 218, 110, 24);

            inputUsername = gcnew TextBox();
            inputUsername->SetBounds(322, 183, 380, 32);

            inputPassword = gcnew TextBox();
            inputPassword->UseSystemPasswordChar = true;
            inputPassword->SetBounds(322, 244, 380, 32);

            labelNotice = gcnew Label();
            labelNotice->ForeColor = Color::Firebrick;
            labelNotice->SetBounds(322, 284, 380, 42);

            buttonSignIn = gcnew Button();
            buttonSignIn->Text = "Sign In";
            buttonSignIn->SetBounds(322, 355, 180, 42);
            buttonSignIn->BackColor = Color::FromArgb(15, 91, 110);
            buttonSignIn->ForeColor = Color::White;
            buttonSignIn->FlatStyle = FlatStyle::Flat;
            buttonSignIn->FlatAppearance->BorderSize = 0;
            buttonSignIn->Click += gcnew EventHandler(this, &frmSignIn::onSignInClicked);

            buttonLeave = gcnew Button();
            buttonLeave->Text = "Cancel";
            buttonLeave->SetBounds(520, 355, 180, 42);
            buttonLeave->Click += gcnew EventHandler(this, &frmSignIn::onLeaveClicked);

            this->Controls->Add(brandPanel);
            this->Controls->Add(heading);
            this->Controls->Add(labelWelcome);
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

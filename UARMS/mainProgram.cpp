#include "forms/frmSignIn.h"
#include "forms/frmWorkspace.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace UarmsCore;

// Windows Forms needs a single-threaded apartment
[STAThreadAttribute]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // loop so Sign Out goes back to the sign-in screen instead of ending the program
    bool keepRunning = true;
    while (keepRunning)
    {
        frmSignIn^ signInScreen = gcnew frmSignIn();
        if (signInScreen->ShowDialog() != System::Windows::Forms::DialogResult::OK)
            break;

        frmWorkspace^ workspace = gcnew frmWorkspace();
        Application::Run(workspace);
        keepRunning = workspace->SignOutRequested;
    }
    return 0;
}
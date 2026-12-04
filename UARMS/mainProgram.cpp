#include "data/StudentRepository.h"
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace UarmsCore;

// Temporary start-up check; the login form replaces this later.
[STAThreadAttribute]
int main(array<String^>^ args)
{
    try
    {
        List<Student^>^ roster = StudentRepository::fetchAllStudents();
        StringBuilder^ report = gcnew StringBuilder();
        for each (Student ^ learner in roster)
            report->AppendLine(learner->ToString());
        MessageBox::Show(report->ToString(),
            String::Format("Database check: {0} students", roster->Count));
    }
    catch (Exception^ ex)
    {
        MessageBox::Show(ex->Message, "Database check failed");
    }
    return 0;
}
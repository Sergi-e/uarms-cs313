#pragma once
#include "frmLecturers.h"
#include "frmAdministrativeStaff.h"
#include "frmFees.h"
#include "frmDepartments.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmAcademicTerms.h"
#include "frmCourseSections.h"
#include "frmStudents.h"
#include "frmRegistration.h"
#include "frmGradeEntry.h"
#include "frmGradeApproval.h"
#include "frmMySections.h"
#include "frmReports.h"
#include "../services/WindowTheme.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class ScreenCatalog abstract sealed
    {
    private:
        static void showInside(Form^ parent, Form^ screen)
        {
            WindowTheme::apply(screen);
            screen->MdiParent = parent;
            screen->Show();
        }

    public:
        // new screens get added here
        static bool tryOpen(String^ caption, Form^ parent)
        {
            if (caption == "Departments") { showInside(parent, gcnew frmDepartments()); return true; }
            if (caption == "Programmes") { showInside(parent, gcnew frmProgrammes()); return true; }
            if (caption == "Courses") { showInside(parent, gcnew frmCourses()); return true; }
            if (caption == "Academic Terms") { showInside(parent, gcnew frmAcademicTerms()); return true; }
            if (caption == "Course Sections") { showInside(parent, gcnew frmCourseSections()); return true; }
            if (caption == "Students") { showInside(parent, gcnew frmStudents()); return true; }
            if (caption == "Register for Courses") { showInside(parent, gcnew frmRegistration()); return true; }
            if (caption == "My Sections") { showInside(parent, gcnew frmMySections()); return true; }
            if (caption == "Enter Grades" || caption == "Submit Grades for Approval")
            {
                showInside(parent, gcnew frmGradeEntry());
                return true;
            }
            if (caption == "Approve Grades") { showInside(parent, gcnew frmGradeApproval()); return true; }
            if (caption == "Transcripts" || caption == "Graduation List" || caption == "My Results" || caption == "My Transcript")
            {
                showInside(parent, gcnew frmReports(caption));
                return true;
            }
            if (caption == "Lecturers") { showInside(parent, gcnew frmLecturers()); return true; }
            if (caption == "Administrative Staff") { showInside(parent, gcnew frmAdministrativeStaff()); return true; }
            if (caption == "Fees") { showInside(parent, gcnew frmFees()); return true; }
            return false;
        }
    };
}

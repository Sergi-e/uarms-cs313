#pragma once
#include "frmDepartments.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmAcademicTerms.h"
#include "frmCourseSections.h"
#include "frmStudents.h"
#include "frmRegistration.h"

namespace UarmsCore {
    using namespace System;
    using namespace System::Windows::Forms;

    // the one place that maps a menu caption to its screen
    public ref class ScreenCatalog abstract sealed
    {
    private:
        static void showInside(Form^ parent, Form^ screen)
        {
            screen->MdiParent = parent;
            screen->Show();
        }

    public:
        // false means that caption has no screen yet
        static bool tryOpen(String^ caption, Form^ parent)
        {
            if (caption == "Departments") { showInside(parent, gcnew frmDepartments()); return true; }
            if (caption == "Programmes") { showInside(parent, gcnew frmProgrammes()); return true; }
            if (caption == "Courses") { showInside(parent, gcnew frmCourses()); return true; }
            if (caption == "Academic Terms") { showInside(parent, gcnew frmAcademicTerms()); return true; }
            if (caption == "Course Sections") { showInside(parent, gcnew frmCourseSections()); return true; }
            if (caption == "Students") { showInside(parent, gcnew frmStudents()); return true; }
            if (caption == "Register for Courses") { showInside(parent, gcnew frmRegistration()); return true; }
            return false;
        }
    };
}
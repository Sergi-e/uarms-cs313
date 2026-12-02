\# UARMS: University Academic Record Management System



CS313 Intermediate Computer Programming semester project.

A Visual C++ Windows Forms application with a MySQL backend that manages

students, faculty, admin staff, departments, programmes, courses,

registrations, grades, fees, transcripts and the graduating list.



\## Requirements

\- Windows 10/11

\- Visual Studio 2022 with the "Desktop development with C++" workload

&#x20; and C++/CLI support

\- XAMPP (Apache and MySQL/MariaDB)

\- MySql.Data.dll (included in the Libraries folder)



\## Setup

1\. Clone the repository to a folder outside OneDrive, for example C:\\dev\\uarms-cs313.

2\. Start XAMPP and click Start on MySQL.

3\. Create the database: open a terminal and run

&#x20;  "C:\\xampp\\mysql\\bin\\mysql.exe" -u root < database\\01\_schema.sql

&#x20;  "C:\\xampp\\mysql\\bin\\mysql.exe" -u root < database\\02\_seed.sql

4\. Open UARMS\\UARMS.sln in Visual Studio.

5\. Check the reference: Project > References should list MySql.Data

&#x20;  (browse to Libraries\\mysql.data.dll if it is missing).

6\. Check the linker: Linker > System > SubSystem = Windows, and

&#x20;  Linker > Advanced > Entry Point = main.

7\. Build and run (Ctrl+Shift+B, then F5).



\## Default login

Seed accounts are listed in database/02\_seed.sql.



\## Project structure

\- UARMS/entities: Person, Student, Faculty, Admin, Course, Grade...

\- UARMS/data: Database class and repositories

\- UARMS/services: registration, GPA, reports

\- UARMS/forms: all Windows Forms screens

\- database: schema, seed data and full backup SQL scripts

\- docs: UML diagrams, database diagram, system description, project report



\## Team

1. Serge Ishimwe
2. Divine Uwase Ingabire
3. Salma Awelana Danzuma Nabonadam


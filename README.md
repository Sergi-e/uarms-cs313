# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming semester project.

UARMS is a Visual C++ Windows Forms application with a MySQL/MariaDB backend for student, staff, academic, registration, grade, fee, transcript, and graduation records.

## Requirements

- Windows 10 or 11
- Visual Studio 2022 with Desktop development with C++ and C++/CLI support
- XAMPP with MariaDB/MySQL
- `MySql.Data.dll` (included in `Libraries`)

## Fresh database setup

1. Start MySQL in XAMPP.
2. Open Command Prompt at the repository root (`C:\dev\uarms-cs313`). Run each command once, in this order:

   ```cmd
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\01_schema.sql
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\02_seed.sql
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\04_ashesi_departments.sql
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\03_ashesi_alignment.sql
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\05_class_year_index.sql
   "C:\xampp\mysql\bin\mysql.exe" -u root < database\06_demo_data.sql
   ```

   The department script runs before the alignment script because the programme inserts in `03_ashesi_alignment.sql` depend on department names added by `04_ashesi_departments.sql`. If the MariaDB root account has a password, add `-p` after `-u root`.

3. Open `UARMS\UARMS.sln` in Visual Studio.
4. Confirm the `MySql.Data` reference points to `Libraries\mysql.data.dll`.
5. Build and run the `Debug | x64` configuration.

`database\uarms_backup.sql` is a full database dump and includes `DROP TABLE` statements. Import it only into a disposable database or after creating a separate backup.

## Default login

Seed accounts and their test passwords are listed in `database\02_seed.sql`.

## Project structure

- `UARMS\entities`: domain entities
- `UARMS\data`: database gateway and repositories
- `UARMS\services`: registration, grades, authentication, and reporting logic
- `UARMS\forms`: Windows Forms screens
- `database`: schema, seed, migration, demo, and backup SQL
- `docs`: UML and database diagrams

## Team

1. Serge Ishimwe
2. Divine Uwase Ingabire
3. Salma Awelana Danzuma Nabonadam

## Collaboration

- `main` should remain buildable. Use a `feature/`, `fix/`, or `docs/` branch and open a pull request.
- Windows Forms `.h` files contain designer code. Follow the file ownership notes in `CONTRIBUTING.md` before changing shared forms or services.
- Never commit passwords, personal data, or build output.

USE uarms;

INSERT INTO departments (department_name) VALUES
 ('Computing and Information Systems'),
 ('Business Administration'),
 ('Engineering');

-- credits_to_graduate is 9 for Computer Science only so the demo data produces a graduate.
-- Use the real credit requirement for production data.
INSERT INTO programmes (department_no, programme_code, programme_name, award_type, credits_to_graduate) VALUES
 (1, 'CMP', 'Computer Science', 'BSc', 9),
 (1, 'MIS', 'Management Information Systems', 'BSc', 120),
 (2, 'BUS', 'Business Administration', 'BSc', 120),
 (3, 'EEE', 'Electrical and Electronic Engineering', 'BSc', 120);

INSERT INTO academic_terms (academic_year, term_label, starts_on, ends_on, term_open) VALUES
 ('2025/2026', 'Semester 1', '2025-09-01', '2025-12-19', 0),
 ('2025/2026', 'Semester 2', '2026-01-19', '2026-05-15', 0),
 ('2026/2027', 'Semester 1', '2026-09-07', '2026-12-18', 1);

-- PLACEHOLDER VALUES: replace with the official grade scale and class thresholds
INSERT INTO grading_bands (band_letter, minimum_score, band_points) VALUES
 ('A', 80, 4.00), ('B+', 75, 3.50), ('B', 70, 3.00), ('C+', 65, 2.50),
 ('C', 60, 2.00), ('D+', 55, 1.50), ('D', 50, 1.00), ('E', 0, 0.00);

INSERT INTO degree_classifications (class_title, minimum_gpa) VALUES
 ('First Class', 3.50),
 ('Second Class Upper', 3.00),
 ('Second Class Lower', 2.50),
 ('Third Class', 2.00);

-- Registry officer (Admin)
INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Mavis', 'Owusu-Ansah', '1988-04-12', 'Female', 'Ghanaian', 'm.owusu@uarms.test');
SET @p_registry = LAST_INSERT_ID();
INSERT INTO administrative_staff (person_no, staff_code, job_title, hired_on)
VALUES (@p_registry, 'AS-201', 'Records Registry Officer', '2022-02-01');
SET @salt = LEFT(SHA2(UUID(), 256), 16);
INSERT INTO login_accounts (person_no, username, password_salt, password_digest, access_role)
VALUES (@p_registry, 'm.owusu', @salt, SHA2(CONCAT(@salt, 'Ledger-Quartz-41'), 256), 'Admin');
SET @a_registry = LAST_INSERT_ID();

-- Lecturers
INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Laetitia', 'Kamanzi', '1981-09-23', 'Female', 'Rwandan', 'l.kamanzi@uarms.test');
SET @p_kamanzi = LAST_INSERT_ID();
INSERT INTO lecturers (person_no, staff_code, department_no, academic_rank, highest_qualification, hired_on)
VALUES (@p_kamanzi, 'LC-014', 1, 'Senior Lecturer', 'PhD Computer Science', '2019-08-15');
SET @salt = LEFT(SHA2(UUID(), 256), 16);
INSERT INTO login_accounts (person_no, username, password_salt, password_digest, access_role)
VALUES (@p_kamanzi, 'l.kamanzi', @salt, SHA2(CONCAT(@salt, 'Orchid#Tide88'), 256), 'Lecturer');
SET @a_kamanzi = LAST_INSERT_ID();

INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Kwesi', 'Adjei-Boateng', '1979-02-17', 'Male', 'Ghanaian', 'k.adjei@uarms.test');
SET @p_adjei = LAST_INSERT_ID();
INSERT INTO lecturers (person_no, staff_code, department_no, academic_rank, highest_qualification, hired_on)
VALUES (@p_adjei, 'LC-027', 2, 'Lecturer', 'MBA', '2021-01-10');
SET @salt = LEFT(SHA2(UUID(), 256), 16);
INSERT INTO login_accounts (person_no, username, password_salt, password_digest, access_role)
VALUES (@p_adjei, 'k.adjei', @salt, SHA2(CONCAT(@salt, 'Saffron_Dune_73'), 256), 'Lecturer');
SET @a_adjei = LAST_INSERT_ID();

-- Students (index numbers come from issue_index_number)
INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Ines', 'Uwimana', '2005-06-14', 'Female', 'Rwandan', 'i.uwimana@uarms.test');
SET @p_ines = LAST_INSERT_ID();
INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level)
VALUES (@p_ines, issue_index_number(1, 2024), 1, 2024, 200);
SET @salt = LEFT(SHA2(UUID(), 256), 16);
INSERT INTO login_accounts (person_no, username, password_salt, password_digest, access_role)
VALUES (@p_ines, 'i.uwimana', @salt, SHA2(CONCAT(@salt, 'Mango-Fern-205'), 256), 'Student');

INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Kofi', 'Mensah-Tetteh', '2004-11-02', 'Male', 'Ghanaian', 'k.mensah@uarms.test');
SET @p_kofi = LAST_INSERT_ID();
INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level)
VALUES (@p_kofi, issue_index_number(1, 2024), 1, 2024, 200);

INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Zainab', 'Bello', '2005-01-29', 'Female', 'Nigerian', 'z.bello@uarms.test');
SET @p_zainab = LAST_INSERT_ID();
INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level)
VALUES (@p_zainab, issue_index_number(2, 2025), 2, 2025, 100);

INSERT INTO people (given_name, surname, born_on, sex, nationality, email_address)
VALUES ('Tendai', 'Moyo', '2004-08-19', 'Male', 'Zimbabwean', 't.moyo@uarms.test');
SET @p_tendai = LAST_INSERT_ID();
INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level)
VALUES (@p_tendai, issue_index_number(3, 2025), 3, 2025, 100);

INSERT INTO courses (programme_no, course_code, course_title, credit_hours, study_level) VALUES
 (1, 'CSIS 112', 'Programming Fundamentals', 3, 100),
 (1, 'MATH 143', 'Discrete Mathematics', 3, 100),
 (1, 'CSIS 261', 'Database Systems', 3, 200),
 (1, 'CSIS 275', 'Object-Oriented Design', 3, 200),
 (3, 'BUSA 118', 'Principles of Management', 3, 100);

INSERT INTO course_sections (course_no, term_no, lecturer_no, seat_limit) VALUES
 (1, 1, @p_kamanzi, 60),
 (2, 1, @p_kamanzi, 60),
 (3, 2, @p_kamanzi, 45),
 (4, 2, @p_kamanzi, 45),
 (5, 1, @p_adjei, 70),
 (4, 3, @p_kamanzi, 45);

INSERT INTO course_registrations (student_no, section_no) VALUES
 (@p_ines, 1), (@p_ines, 2), (@p_ines, 3), (@p_ines, 4),
 (@p_kofi, 1), (@p_kofi, 2), (@p_kofi, 3),
 (@p_tendai, 5);

-- Letter and points are filled in by the trigger from grading_bands
INSERT INTO grade_entries (registration_no, raw_score, workflow_state, entered_by, approved_by) VALUES
 (1, 87.00, 'Approved',  @a_kamanzi, @a_registry),
 (2, 78.00, 'Approved',  @a_kamanzi, @a_registry),
 (3, 92.00, 'Approved',  @a_kamanzi, @a_registry),
 (4, 81.00, 'Submitted', @a_kamanzi, NULL),
 (5, 64.00, 'Approved',  @a_kamanzi, @a_registry),
 (6, 71.00, 'Approved',  @a_kamanzi, @a_registry),
 (7, 55.00, 'Draft',     @a_kamanzi, NULL),
 (8, 68.00, 'Approved',  @a_adjei,   @a_registry);

INSERT INTO fee_ledger (student_no, term_no, amount_billed, amount_settled, last_payment_on) VALUES
 (@p_ines,   3, 4200.00, 4200.00, '2026-09-02'),
 (@p_kofi,   3, 4200.00, 2500.00, '2026-09-10'),
 (@p_zainab, 3, 4200.00,    0.00, NULL);
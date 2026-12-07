USE uarms;

UPDATE courses SET credit_hours = 1.0 WHERE credit_hours > 1;

-- demo data only
INSERT INTO people (given_name, surname, born_on, sex, email_address)
SELECT d.first_name, d.last_name, d.born, d.sex, d.email
FROM (
    SELECT 'Kofi' AS first_name, 'Mensah' AS last_name, '2005-03-14' AS born, 'Male' AS sex, 'kofi.mensah@demo.test' AS email
    UNION ALL SELECT 'Ama', 'Sarpong', '2005-07-02', 'Female', 'ama.sarpong@demo.test'
    UNION ALL SELECT 'Yaw', 'Boateng', '2005-11-21', 'Male', 'yaw.boateng@demo.test'
    UNION ALL SELECT 'Akosua', 'Darko', '2005-01-30', 'Female', 'akosua.darko@demo.test'
    UNION ALL SELECT 'Kwesi', 'Appiah', '2005-09-09', 'Male', 'kwesi.appiah@demo.test'
    UNION ALL SELECT 'Efua', 'Asante', '2006-04-18', 'Female', 'efua.asante@demo.test'
    UNION ALL SELECT 'Nana', 'Agyeman', '2006-08-05', 'Male', 'nana.agyeman@demo.test'
    UNION ALL SELECT 'Eric', 'Mugisha', '2007-02-11', 'Male', 'eric.mugisha@demo.test'
    UNION ALL SELECT 'Aline', 'Uwase', '2007-05-27', 'Female', 'aline.uwase@demo.test'
    UNION ALL SELECT 'Jean', 'Habimana', '2007-10-03', 'Male', 'jean.habimana@demo.test'
    UNION ALL SELECT 'Grace', 'Mukamana', '2007-12-15', 'Female', 'grace.mukamana@demo.test'
    UNION ALL SELECT 'Kwame', 'Osei', '2007-06-24', 'Male', 'kwame.osei@demo.test'
) d
WHERE NOT EXISTS (SELECT 1 FROM people p WHERE p.email_address = d.email);

INSERT INTO students (person_no, index_number, programme_no, intake_year, current_level, standing)
SELECT p.person_no, d.idx, (SELECT programme_no FROM programmes WHERE programme_code = 'CMP'),
       d.intake, d.lvl, 'Active'
FROM (
    SELECT 'kofi.mensah@demo.test' AS email, '01012028' AS idx, 2024 AS intake, 300 AS lvl
    UNION ALL SELECT 'ama.sarpong@demo.test', '01022028', 2024, 300
    UNION ALL SELECT 'yaw.boateng@demo.test', '01032028', 2024, 300
    UNION ALL SELECT 'akosua.darko@demo.test', '01042028', 2024, 300
    UNION ALL SELECT 'kwesi.appiah@demo.test', '01052028', 2024, 300
    UNION ALL SELECT 'efua.asante@demo.test', '01012029', 2025, 200
    UNION ALL SELECT 'nana.agyeman@demo.test', '01022029', 2025, 200
    UNION ALL SELECT 'eric.mugisha@demo.test', '01012030', 2026, 100
    UNION ALL SELECT 'aline.uwase@demo.test', '01022030', 2026, 100
    UNION ALL SELECT 'jean.habimana@demo.test', '01032030', 2026, 100
    UNION ALL SELECT 'grace.mukamana@demo.test', '01042030', 2026, 100
    UNION ALL SELECT 'kwame.osei@demo.test', '01052030', 2026, 100
) d
JOIN people p ON p.email_address = d.email
WHERE NOT EXISTS (SELECT 1 FROM students s WHERE s.person_no = p.person_no);

INSERT INTO course_registrations (student_no, section_no, registered_on, registration_status)
SELECT p.person_no, c.section_no, '2025-09-01', 'Registered'
FROM people p
CROSS JOIN (SELECT 1 AS section_no UNION ALL SELECT 2 UNION ALL SELECT 3 UNION ALL SELECT 4) c
WHERE p.email_address IN ('kofi.mensah@demo.test', 'ama.sarpong@demo.test', 'yaw.boateng@demo.test',
    'akosua.darko@demo.test', 'kwesi.appiah@demo.test', 'efua.asante@demo.test', 'nana.agyeman@demo.test')
AND NOT EXISTS (SELECT 1 FROM course_registrations r WHERE r.student_no = p.person_no AND r.section_no = c.section_no);

INSERT INTO course_registrations (student_no, section_no, registered_on, registration_status)
SELECT p.person_no, 6, '2026-09-01', 'Registered'
FROM people p
WHERE p.email_address IN ('eric.mugisha@demo.test', 'aline.uwase@demo.test', 'jean.habimana@demo.test',
    'grace.mukamana@demo.test', 'kwame.osei@demo.test')
AND NOT EXISTS (SELECT 1 FROM course_registrations r WHERE r.student_no = p.person_no AND r.section_no = 6);

SET @entered_by = (SELECT account_no FROM login_accounts WHERE username = 'l.kamanzi');
SET @approved_by = (SELECT account_no FROM login_accounts WHERE username = 'm.owusu');

INSERT INTO grade_entries (registration_no, raw_score, workflow_state, entered_by, last_changed_by, last_changed_at)
SELECT r.registration_no,
       CASE r.section_no WHEN 1 THEN d.s1 WHEN 2 THEN d.s2 WHEN 3 THEN d.s3 ELSE d.s4 END,
       'Draft', @entered_by, @entered_by, NOW()
FROM (
    SELECT 'kofi.mensah@demo.test' AS email, 85 AS s1, 82 AS s2, 88 AS s3, 81 AS s4
    UNION ALL SELECT 'ama.sarpong@demo.test', 86, 90, 83, 84
    UNION ALL SELECT 'yaw.boateng@demo.test', 80, 76, 72, 77
    UNION ALL SELECT 'akosua.darko@demo.test', 71, 66, 62, 74
    UNION ALL SELECT 'kwesi.appiah@demo.test', 62, 63, 66, 67
    UNION ALL SELECT 'efua.asante@demo.test', 88, 91, 84, 87
    UNION ALL SELECT 'nana.agyeman@demo.test', 75, 77, 72, 70
) d
JOIN people p ON p.email_address = d.email
JOIN course_registrations r ON r.student_no = p.person_no AND r.section_no IN (1, 2, 3, 4)
WHERE NOT EXISTS (SELECT 1 FROM grade_entries g WHERE g.registration_no = r.registration_no);

UPDATE grade_entries g
JOIN course_registrations r ON r.registration_no = g.registration_no
JOIN people p ON p.person_no = r.student_no
SET g.workflow_state = 'Submitted', g.last_changed_by = @entered_by, g.last_changed_at = NOW()
WHERE p.email_address LIKE '%@demo.test' AND g.workflow_state = 'Draft';

UPDATE grade_entries g
JOIN course_registrations r ON r.registration_no = g.registration_no
JOIN people p ON p.person_no = r.student_no
SET g.workflow_state = 'Approved', g.approved_by = @approved_by,
    g.last_changed_by = @approved_by, g.last_changed_at = NOW()
WHERE p.email_address LIKE '%@demo.test' AND g.workflow_state = 'Submitted';

-- demo threshold, set back to 33.5
UPDATE programmes SET credits_to_graduate = 4.0 WHERE programme_code = 'CMP';

USE uarms;

-- the real Ashesi departments, safe to run more than once
UPDATE departments SET department_name = 'Computer Science and Information Systems' WHERE department_no = 1;

INSERT INTO departments (department_name)
SELECT v.name FROM (
    SELECT 'Economics' AS name
    UNION ALL SELECT 'Executive Education'
    UNION ALL SELECT 'Humanities and Social Sciences'
    UNION ALL SELECT 'Law'
) v
WHERE NOT EXISTS (SELECT 1 FROM departments d WHERE d.department_name = v.name);

-- seeded courses start at one unit, halves are set by hand
UPDATE courses SET credit_hours = 1.0 WHERE credit_hours > 1;
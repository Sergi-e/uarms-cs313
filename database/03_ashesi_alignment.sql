USE uarms;

-- Ashesi counts units, so these columns need half units like 33.5
ALTER TABLE programmes MODIFY COLUMN award_type ENUM('BSc','BA','LLB','MSc','MA','PhD') NOT NULL;
ALTER TABLE programmes MODIFY COLUMN credits_to_graduate DECIMAL(4,1) NOT NULL DEFAULT 33.5;
ALTER TABLE courses MODIFY COLUMN credit_hours DECIMAL(3,1) NOT NULL;

-- 33.5 is Ashesi's minimum, some programmes need more
UPDATE programmes SET credits_to_graduate = 33.5;

-- Cape Coast First Class starts at 3.60
UPDATE degree_classifications SET minimum_gpa = 3.60 WHERE class_title = 'First Class';

INSERT INTO programmes (department_no, programme_code, programme_name, award_type, credits_to_graduate)
SELECT d.department_no, v.code, v.title, v.award, 33.5
FROM (
    SELECT 'Economics' AS dept, 'ECO' AS code, 'Economics' AS title, 'BSc' AS award
    UNION ALL SELECT 'Engineering', 'CEN', 'Computer Engineering', 'BSc'
    UNION ALL SELECT 'Engineering', 'MEC', 'Mechanical Engineering', 'BSc'
    UNION ALL SELECT 'Engineering', 'MTR', 'Mechatronic Engineering', 'BSc'
    UNION ALL SELECT 'Engineering', 'BIE', 'Biological Engineering', 'BSc'
    UNION ALL SELECT 'Law', 'LAW', 'Law with Public Policy', 'LLB'
) v
JOIN departments d ON d.department_name = v.dept
WHERE NOT EXISTS (SELECT 1 FROM programmes p WHERE p.programme_code = v.code);
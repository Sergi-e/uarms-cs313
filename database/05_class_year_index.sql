USE uarms;

-- index number now ends with the class year
DROP FUNCTION IF EXISTS issue_index_number;

DELIMITER //
CREATE FUNCTION issue_index_number(programme_in INT, intake_in INT) RETURNS CHAR(8)
READS SQL DATA
BEGIN
    DECLARE class_year INT;
    DECLARE next_number INT;
    SET class_year = intake_in + 4;
    SELECT COALESCE(MAX(CAST(LEFT(index_number, 4) AS UNSIGNED)), 0) + 1
    INTO next_number
    FROM students
    WHERE RIGHT(index_number, 4) = CAST(class_year AS CHAR);
    RETURN CONCAT(LPAD(next_number, 4, '0'), class_year);
END//
DELIMITER ;

UPDATE students s
JOIN (
    SELECT person_no, ROW_NUMBER() OVER (PARTITION BY intake_year ORDER BY person_no) AS seq
    FROM students
) r ON r.person_no = s.person_no
SET s.index_number = CONCAT(LPAD(r.seq, 4, '0'), s.intake_year + 4);

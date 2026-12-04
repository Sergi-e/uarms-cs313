-- UARMS schema. Re-running this script wipes and rebuilds the whole database.
DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE uarms;

-- Base table for every human in the system (Student, Lecturer, AdministrativeStaff extend it)
CREATE TABLE people (
  person_no     INT AUTO_INCREMENT PRIMARY KEY,
  given_name    VARCHAR(100) NOT NULL,
  surname       VARCHAR(100) NOT NULL,
  middle_names  VARCHAR(100) NULL,
  born_on       DATE NOT NULL,
  sex           ENUM('Female','Male','Other') NOT NULL,
  nationality   VARCHAR(100) NULL,
  email_address VARCHAR(150) NOT NULL UNIQUE,
  phone_number  VARCHAR(30) NULL,
  home_address  VARCHAR(255) NULL,
  photo_file    VARCHAR(255) NULL,
  date_recorded TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
  INDEX idx_people_surname (surname, given_name)
) ENGINE=InnoDB;

CREATE TABLE login_accounts (
  account_no      INT AUTO_INCREMENT PRIMARY KEY,
  person_no       INT NOT NULL UNIQUE,
  username        VARCHAR(100) NOT NULL UNIQUE,
  password_salt   CHAR(16) NOT NULL,
  password_digest CHAR(64) NOT NULL,
  access_role     ENUM('Admin','Lecturer','Student') NOT NULL,
  account_enabled TINYINT(1) NOT NULL DEFAULT 1,
  failed_attempts INT NOT NULL DEFAULT 0,
  locked_until    DATETIME NULL,
  last_signed_in  DATETIME NULL,
  CONSTRAINT fk_account_person FOREIGN KEY (person_no)
    REFERENCES people(person_no) ON DELETE CASCADE
) ENGINE=InnoDB;

CREATE TABLE departments (
  department_no   INT AUTO_INCREMENT PRIMARY KEY,
  department_name VARCHAR(200) NOT NULL UNIQUE,
  archived_on     DATE NULL
) ENGINE=InnoDB;

CREATE TABLE programmes (
  programme_no        INT AUTO_INCREMENT PRIMARY KEY,
  department_no       INT NOT NULL,
  programme_code      VARCHAR(10) NOT NULL UNIQUE,
  programme_name      VARCHAR(200) NOT NULL UNIQUE,
  award_type          ENUM('BSc','BA','MSc','MA','PhD') NOT NULL,
  credits_to_graduate INT NOT NULL DEFAULT 120,
  archived_on         DATE NULL,
  CONSTRAINT fk_programme_department FOREIGN KEY (department_no)
    REFERENCES departments(department_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE students (
  person_no       INT PRIMARY KEY,
  index_number    CHAR(8) NOT NULL UNIQUE,
  programme_no    INT NOT NULL,
  intake_year     INT NOT NULL,
  current_level   INT NOT NULL DEFAULT 100,
  standing        ENUM('Active','Deferred','Graduated','Withdrawn') NOT NULL DEFAULT 'Active',
  guardian_name   VARCHAR(150) NULL,
  guardian_phone  VARCHAR(30) NULL,
  previous_school VARCHAR(200) NULL,
  CONSTRAINT fk_student_person FOREIGN KEY (person_no)
    REFERENCES people(person_no) ON DELETE CASCADE,
  CONSTRAINT fk_student_programme FOREIGN KEY (programme_no)
    REFERENCES programmes(programme_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE lecturers (
  person_no             INT PRIMARY KEY,
  staff_code            VARCHAR(20) NOT NULL UNIQUE,
  department_no         INT NOT NULL,
  academic_rank         VARCHAR(100) NULL,
  highest_qualification VARCHAR(200) NULL,
  hired_on              DATE NULL,
  contract_type         ENUM('Full-time','Part-time','Contract') NOT NULL DEFAULT 'Full-time',
  CONSTRAINT fk_lecturer_person FOREIGN KEY (person_no)
    REFERENCES people(person_no) ON DELETE CASCADE,
  CONSTRAINT fk_lecturer_department FOREIGN KEY (department_no)
    REFERENCES departments(department_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE administrative_staff (
  person_no  INT PRIMARY KEY,
  staff_code VARCHAR(20) NOT NULL UNIQUE,
  job_title  VARCHAR(100) NULL,
  hired_on   DATE NULL,
  CONSTRAINT fk_admin_person FOREIGN KEY (person_no)
    REFERENCES people(person_no) ON DELETE CASCADE
) ENGINE=InnoDB;

CREATE TABLE academic_terms (
  term_no       INT AUTO_INCREMENT PRIMARY KEY,
  academic_year VARCHAR(9) NOT NULL,
  term_label    ENUM('Semester 1','Semester 2','Summer') NOT NULL,
  starts_on     DATE NULL,
  ends_on       DATE NULL,
  term_open     TINYINT(1) NOT NULL DEFAULT 0,
  UNIQUE KEY uq_term (academic_year, term_label)
) ENGINE=InnoDB;

CREATE TABLE courses (
  course_no    INT AUTO_INCREMENT PRIMARY KEY,
  programme_no INT NOT NULL,
  course_code  VARCHAR(50) NOT NULL UNIQUE,
  course_title VARCHAR(300) NOT NULL,
  credit_hours INT NOT NULL,
  study_level  INT NOT NULL,
  archived_on  DATE NULL,
  CONSTRAINT fk_course_programme FOREIGN KEY (programme_no)
    REFERENCES programmes(programme_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

-- One course taught in one term by one lecturer
CREATE TABLE course_sections (
  section_no  INT AUTO_INCREMENT PRIMARY KEY,
  course_no   INT NOT NULL,
  term_no     INT NOT NULL,
  lecturer_no INT NOT NULL,
  seat_limit  INT NOT NULL DEFAULT 60,
  UNIQUE KEY uq_section (course_no, term_no),
  CONSTRAINT fk_section_course FOREIGN KEY (course_no)
    REFERENCES courses(course_no) ON DELETE RESTRICT,
  CONSTRAINT fk_section_term FOREIGN KEY (term_no)
    REFERENCES academic_terms(term_no) ON DELETE RESTRICT,
  CONSTRAINT fk_section_lecturer FOREIGN KEY (lecturer_no)
    REFERENCES lecturers(person_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE course_registrations (
  registration_no     INT AUTO_INCREMENT PRIMARY KEY,
  student_no          INT NOT NULL,
  section_no          INT NOT NULL,
  registered_on       DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  registration_status ENUM('Registered','Dropped') NOT NULL DEFAULT 'Registered',
  UNIQUE KEY uq_registration (student_no, section_no),
  CONSTRAINT fk_registration_student FOREIGN KEY (student_no)
    REFERENCES students(person_no) ON DELETE RESTRICT,
  CONSTRAINT fk_registration_section FOREIGN KEY (section_no)
    REFERENCES course_sections(section_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE grading_bands (
  band_letter   VARCHAR(2) PRIMARY KEY,
  minimum_score DECIMAL(5,2) NOT NULL,
  band_points   DECIMAL(3,2) NOT NULL
) ENGINE=InnoDB;

CREATE TABLE degree_classifications (
  class_title VARCHAR(50) PRIMARY KEY,
  minimum_gpa DECIMAL(3,2) NOT NULL
) ENGINE=InnoDB;

-- Grade with an approval workflow: Draft -> Submitted -> Approved
CREATE TABLE grade_entries (
  entry_no        INT AUTO_INCREMENT PRIMARY KEY,
  registration_no INT NOT NULL UNIQUE,
  raw_score       DECIMAL(5,2) NOT NULL,
  letter_awarded  VARCHAR(2) NOT NULL DEFAULT 'E',
  points_awarded  DECIMAL(3,2) NOT NULL DEFAULT 0,
  workflow_state  ENUM('Draft','Submitted','Approved') NOT NULL DEFAULT 'Draft',
  entered_by      INT NOT NULL,
  approved_by     INT NULL,
  last_changed_by INT NULL,
  last_changed_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  CONSTRAINT chk_score_range CHECK (raw_score BETWEEN 0 AND 100),
  CONSTRAINT fk_grade_registration FOREIGN KEY (registration_no)
    REFERENCES course_registrations(registration_no) ON DELETE RESTRICT,
  CONSTRAINT fk_grade_enterer FOREIGN KEY (entered_by)
    REFERENCES login_accounts(account_no) ON DELETE RESTRICT,
  CONSTRAINT fk_grade_approver FOREIGN KEY (approved_by)
    REFERENCES login_accounts(account_no) ON DELETE RESTRICT,
  CONSTRAINT fk_grade_changer FOREIGN KEY (last_changed_by)
    REFERENCES login_accounts(account_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

-- Every score or state change is kept here
CREATE TABLE grade_revisions (
  revision_no  INT AUTO_INCREMENT PRIMARY KEY,
  entry_no     INT NOT NULL,
  score_before DECIMAL(5,2) NULL,
  score_after  DECIMAL(5,2) NOT NULL,
  state_before ENUM('Draft','Submitted','Approved') NULL,
  state_after  ENUM('Draft','Submitted','Approved') NOT NULL,
  changed_by   INT NULL,
  changed_at   DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  CONSTRAINT fk_revision_entry FOREIGN KEY (entry_no)
    REFERENCES grade_entries(entry_no) ON DELETE CASCADE,
  CONSTRAINT fk_revision_changer FOREIGN KEY (changed_by)
    REFERENCES login_accounts(account_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE fee_ledger (
  ledger_no       INT AUTO_INCREMENT PRIMARY KEY,
  student_no      INT NOT NULL,
  term_no         INT NOT NULL,
  amount_billed   DECIMAL(10,2) NOT NULL,
  amount_settled  DECIMAL(10,2) NOT NULL DEFAULT 0,
  last_payment_on DATE NULL,
  UNIQUE KEY uq_fee_line (student_no, term_no),
  CONSTRAINT fk_fee_student FOREIGN KEY (student_no)
    REFERENCES students(person_no) ON DELETE RESTRICT,
  CONSTRAINT fk_fee_term FOREIGN KEY (term_no)
    REFERENCES academic_terms(term_no) ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE audit_trail (
  trail_no     BIGINT AUTO_INCREMENT PRIMARY KEY,
  account_no   INT NULL,
  action_taken VARCHAR(50) NOT NULL,
  target_table VARCHAR(50) NULL,
  target_key   INT NULL,
  detail_text  VARCHAR(500) NULL,
  logged_at    DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  INDEX idx_trail_account (account_no),
  CONSTRAINT fk_trail_account FOREIGN KEY (account_no)
    REFERENCES login_accounts(account_no) ON DELETE SET NULL
) ENGINE=InnoDB;

-- Running counter behind generated index numbers
CREATE TABLE index_counters (
  intake_year   INT NOT NULL,
  programme_no  INT NOT NULL,
  last_sequence INT NOT NULL,
  PRIMARY KEY (intake_year, programme_no)
) ENGINE=InnoDB;

DELIMITER $$

-- Builds an 8-digit index number: intake year (2 digits) + programme number (2) + sequence (4)
CREATE FUNCTION issue_index_number(p_programme_no INT, p_intake_year INT)
RETURNS CHAR(8)
MODIFIES SQL DATA
BEGIN
  INSERT INTO index_counters (intake_year, programme_no, last_sequence)
  VALUES (p_intake_year, p_programme_no, LAST_INSERT_ID(1))
  ON DUPLICATE KEY UPDATE last_sequence = LAST_INSERT_ID(last_sequence + 1);
  RETURN CONCAT(RIGHT(p_intake_year, 2), LPAD(p_programme_no, 2, '0'), LPAD(LAST_INSERT_ID(), 4, '0'));
END$$

-- Call after every login attempt. Five failures lock the account for 15 minutes.
CREATE PROCEDURE note_login_attempt(IN p_username VARCHAR(100), IN p_succeeded TINYINT)
BEGIN
  IF p_succeeded = 1 THEN
    UPDATE login_accounts
       SET failed_attempts = 0, locked_until = NULL, last_signed_in = NOW()
     WHERE username = p_username;
  ELSE
    -- In an UPDATE, assignments run left to right, so failed_attempts is already incremented below
    UPDATE login_accounts
       SET failed_attempts = failed_attempts + 1,
           locked_until = IF(failed_attempts >= 5, DATE_ADD(NOW(), INTERVAL 15 MINUTE), locked_until)
     WHERE username = p_username;
  END IF;
END$$

CREATE TRIGGER before_grade_entry_insert BEFORE INSERT ON grade_entries
FOR EACH ROW
BEGIN
  DECLARE band_hit VARCHAR(2);
  DECLARE points_hit DECIMAL(3,2);
  IF NEW.workflow_state = 'Approved' AND NEW.approved_by IS NULL THEN
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'An approval must name the approving account.';
  END IF;
  IF NEW.workflow_state = 'Approved' AND NEW.approved_by = NEW.entered_by THEN
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A grade cannot be approved by the account that entered it.';
  END IF;
  SELECT band_letter, band_points INTO band_hit, points_hit
    FROM grading_bands
   WHERE minimum_score <= NEW.raw_score
   ORDER BY minimum_score DESC
   LIMIT 1;
  SET NEW.letter_awarded = band_hit;
  SET NEW.points_awarded = points_hit;
  SET NEW.last_changed_by = NEW.entered_by;
END$$

CREATE TRIGGER before_grade_entry_update BEFORE UPDATE ON grade_entries
FOR EACH ROW
BEGIN
  DECLARE band_hit VARCHAR(2);
  DECLARE points_hit DECIMAL(3,2);
  IF OLD.workflow_state = 'Approved' AND NEW.workflow_state = 'Approved'
     AND NEW.raw_score <> OLD.raw_score THEN
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT =
      'Approved grades are locked. Set the entry back to Submitted before changing the score.';
  END IF;
  IF NEW.workflow_state = 'Approved' AND NEW.approved_by IS NULL THEN
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'An approval must name the approving account.';
  END IF;
  IF NEW.workflow_state = 'Approved' AND NEW.approved_by = NEW.entered_by THEN
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A grade cannot be approved by the account that entered it.';
  END IF;
  SELECT band_letter, band_points INTO band_hit, points_hit
    FROM grading_bands
   WHERE minimum_score <= NEW.raw_score
   ORDER BY minimum_score DESC
   LIMIT 1;
  SET NEW.letter_awarded = band_hit;
  SET NEW.points_awarded = points_hit;
END$$

CREATE TRIGGER after_grade_entry_insert AFTER INSERT ON grade_entries
FOR EACH ROW
  INSERT INTO grade_revisions (entry_no, score_before, score_after, state_before, state_after, changed_by)
  VALUES (NEW.entry_no, NULL, NEW.raw_score, NULL, NEW.workflow_state, NEW.last_changed_by)$$

-- The application must set last_changed_by on every UPDATE of grade_entries
CREATE TRIGGER after_grade_entry_update AFTER UPDATE ON grade_entries
FOR EACH ROW
BEGIN
  IF NEW.raw_score <> OLD.raw_score OR NEW.workflow_state <> OLD.workflow_state THEN
    INSERT INTO grade_revisions (entry_no, score_before, score_after, state_before, state_after, changed_by)
    VALUES (NEW.entry_no, OLD.raw_score, NEW.raw_score, OLD.workflow_state, NEW.workflow_state, NEW.last_changed_by);
  END IF;
END$$

DELIMITER ;

-- Only approved grades appear in these views, so students never see drafts
CREATE VIEW v_approved_results AS
SELECT s.person_no AS student_no, s.index_number,
       t.term_no, t.academic_year, t.term_label,
       c.course_code, c.course_title, c.credit_hours,
       g.raw_score, g.letter_awarded, g.points_awarded
  FROM grade_entries g
  JOIN course_registrations r ON r.registration_no = g.registration_no
  JOIN students s ON s.person_no = r.student_no
  JOIN course_sections cs ON cs.section_no = r.section_no
  JOIN courses c ON c.course_no = cs.course_no
  JOIN academic_terms t ON t.term_no = cs.term_no
 WHERE g.workflow_state = 'Approved' AND r.registration_status = 'Registered';

CREATE VIEW v_student_standing AS
SELECT student_no, index_number,
       SUM(credit_hours) AS credits_attempted,
       SUM(CASE WHEN points_awarded > 0 THEN credit_hours ELSE 0 END) AS credits_earned,
       ROUND(SUM(points_awarded * credit_hours) / SUM(credit_hours), 2) AS cumulative_gpa
  FROM v_approved_results
 GROUP BY student_no, index_number;

CREATE VIEW v_transcript_lines AS
SELECT r.student_no, r.index_number,
       CONCAT(p.given_name, ' ', p.surname) AS student_name,
       r.academic_year, r.term_label, r.course_code, r.course_title,
       r.credit_hours, r.raw_score, r.letter_awarded, r.points_awarded
  FROM v_approved_results r
  JOIN people p ON p.person_no = r.student_no;

CREATE VIEW v_graduation_candidates AS
SELECT st.person_no AS student_no, st.index_number,
       CONCAT(p.given_name, ' ', p.surname) AS student_name,
       pr.programme_name, sd.credits_earned, sd.cumulative_gpa,
       (SELECT dc.class_title FROM degree_classifications dc
         WHERE dc.minimum_gpa <= sd.cumulative_gpa
         ORDER BY dc.minimum_gpa DESC LIMIT 1) AS degree_class
  FROM v_student_standing sd
  JOIN students st ON st.person_no = sd.student_no
  JOIN people p ON p.person_no = st.person_no
  JOIN programmes pr ON pr.programme_no = st.programme_no
 WHERE st.standing = 'Active' AND sd.credits_earned >= pr.credits_to_graduate;
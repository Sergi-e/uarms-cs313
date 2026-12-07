-- MariaDB dump 10.19  Distrib 10.4.32-MariaDB, for Win64 (AMD64)
--
-- Host: localhost    Database: uarms
-- ------------------------------------------------------
-- Server version	10.4.32-MariaDB

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `uarms`
--

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `uarms` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci */;

USE `uarms`;

--
-- Table structure for table `academic_terms`
--

DROP TABLE IF EXISTS `academic_terms`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `academic_terms` (
  `term_no` int(11) NOT NULL AUTO_INCREMENT,
  `academic_year` varchar(9) NOT NULL,
  `term_label` enum('Semester 1','Semester 2','Summer') NOT NULL,
  `starts_on` date DEFAULT NULL,
  `ends_on` date DEFAULT NULL,
  `term_open` tinyint(1) NOT NULL DEFAULT 0,
  PRIMARY KEY (`term_no`),
  UNIQUE KEY `uq_term` (`academic_year`,`term_label`)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `academic_terms`
--

LOCK TABLES `academic_terms` WRITE;
/*!40000 ALTER TABLE `academic_terms` DISABLE KEYS */;
INSERT INTO `academic_terms` VALUES (1,'2025/2026','Semester 1','2025-09-01','2025-12-19',0),(2,'2025/2026','Semester 2','2026-01-19','2026-05-15',0),(3,'2026/2027','Semester 1','2026-09-07','2026-12-18',1);
/*!40000 ALTER TABLE `academic_terms` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `administrative_staff`
--

DROP TABLE IF EXISTS `administrative_staff`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `administrative_staff` (
  `person_no` int(11) NOT NULL,
  `staff_code` varchar(20) NOT NULL,
  `job_title` varchar(100) DEFAULT NULL,
  `hired_on` date DEFAULT NULL,
  PRIMARY KEY (`person_no`),
  UNIQUE KEY `staff_code` (`staff_code`),
  CONSTRAINT `fk_admin_person` FOREIGN KEY (`person_no`) REFERENCES `people` (`person_no`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `administrative_staff`
--

LOCK TABLES `administrative_staff` WRITE;
/*!40000 ALTER TABLE `administrative_staff` DISABLE KEYS */;
INSERT INTO `administrative_staff` VALUES (1,'AS-201','Records Registry Officer','2022-02-01');
/*!40000 ALTER TABLE `administrative_staff` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `audit_trail`
--

DROP TABLE IF EXISTS `audit_trail`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `audit_trail` (
  `trail_no` bigint(20) NOT NULL AUTO_INCREMENT,
  `account_no` int(11) DEFAULT NULL,
  `action_taken` varchar(50) NOT NULL,
  `target_table` varchar(50) DEFAULT NULL,
  `target_key` int(11) DEFAULT NULL,
  `detail_text` varchar(500) DEFAULT NULL,
  `logged_at` datetime NOT NULL DEFAULT current_timestamp(),
  PRIMARY KEY (`trail_no`),
  KEY `idx_trail_account` (`account_no`),
  CONSTRAINT `fk_trail_account` FOREIGN KEY (`account_no`) REFERENCES `login_accounts` (`account_no`) ON DELETE SET NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `audit_trail`
--

LOCK TABLES `audit_trail` WRITE;
/*!40000 ALTER TABLE `audit_trail` DISABLE KEYS */;
/*!40000 ALTER TABLE `audit_trail` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_registrations`
--

DROP TABLE IF EXISTS `course_registrations`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `course_registrations` (
  `registration_no` int(11) NOT NULL AUTO_INCREMENT,
  `student_no` int(11) NOT NULL,
  `section_no` int(11) NOT NULL,
  `registered_on` datetime NOT NULL DEFAULT current_timestamp(),
  `registration_status` enum('Registered','Dropped') NOT NULL DEFAULT 'Registered',
  PRIMARY KEY (`registration_no`),
  UNIQUE KEY `uq_registration` (`student_no`,`section_no`),
  KEY `fk_registration_section` (`section_no`),
  CONSTRAINT `fk_registration_section` FOREIGN KEY (`section_no`) REFERENCES `course_sections` (`section_no`),
  CONSTRAINT `fk_registration_student` FOREIGN KEY (`student_no`) REFERENCES `students` (`person_no`)
) ENGINE=InnoDB AUTO_INCREMENT=47 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_registrations`
--

LOCK TABLES `course_registrations` WRITE;
/*!40000 ALTER TABLE `course_registrations` DISABLE KEYS */;
INSERT INTO `course_registrations` VALUES (1,4,1,'2026-12-05 15:03:18','Registered'),(2,4,2,'2026-12-05 15:03:18','Registered'),(3,4,3,'2026-12-05 15:03:18','Registered'),(4,4,4,'2026-12-05 15:03:18','Registered'),(5,5,1,'2026-12-05 15:03:18','Registered'),(6,5,2,'2026-12-05 15:03:18','Registered'),(7,5,3,'2026-12-05 15:03:18','Registered'),(8,7,5,'2026-12-05 15:03:18','Registered'),(9,11,1,'2025-09-01 00:00:00','Registered'),(10,11,2,'2025-09-01 00:00:00','Registered'),(11,11,3,'2025-09-01 00:00:00','Registered'),(12,11,4,'2025-09-01 00:00:00','Registered'),(13,9,1,'2025-09-01 00:00:00','Registered'),(14,9,2,'2025-09-01 00:00:00','Registered'),(15,9,3,'2025-09-01 00:00:00','Registered'),(16,9,4,'2025-09-01 00:00:00','Registered'),(17,13,1,'2025-09-01 00:00:00','Registered'),(18,13,2,'2025-09-01 00:00:00','Registered'),(19,13,3,'2025-09-01 00:00:00','Registered'),(20,13,4,'2025-09-01 00:00:00','Registered'),(21,8,1,'2025-09-01 00:00:00','Registered'),(22,8,2,'2025-09-01 00:00:00','Registered'),(23,8,3,'2025-09-01 00:00:00','Registered'),(24,8,4,'2025-09-01 00:00:00','Registered'),(25,12,1,'2025-09-01 00:00:00','Registered'),(26,12,2,'2025-09-01 00:00:00','Registered'),(27,12,3,'2025-09-01 00:00:00','Registered'),(28,12,4,'2025-09-01 00:00:00','Registered'),(29,14,1,'2025-09-01 00:00:00','Registered'),(30,14,2,'2025-09-01 00:00:00','Registered'),(31,14,3,'2025-09-01 00:00:00','Registered'),(32,14,4,'2025-09-01 00:00:00','Registered'),(33,10,1,'2025-09-01 00:00:00','Registered'),(34,10,2,'2025-09-01 00:00:00','Registered'),(35,10,3,'2025-09-01 00:00:00','Registered'),(36,10,4,'2025-09-01 00:00:00','Registered'),(40,16,6,'2026-09-01 00:00:00','Registered'),(41,15,6,'2026-09-01 00:00:00','Registered'),(42,18,6,'2026-09-01 00:00:00','Registered'),(43,17,6,'2026-09-01 00:00:00','Registered'),(44,19,6,'2026-09-01 00:00:00','Registered');
/*!40000 ALTER TABLE `course_registrations` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_sections`
--

DROP TABLE IF EXISTS `course_sections`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `course_sections` (
  `section_no` int(11) NOT NULL AUTO_INCREMENT,
  `course_no` int(11) NOT NULL,
  `term_no` int(11) NOT NULL,
  `lecturer_no` int(11) NOT NULL,
  `seat_limit` int(11) NOT NULL DEFAULT 60,
  PRIMARY KEY (`section_no`),
  UNIQUE KEY `uq_section` (`course_no`,`term_no`),
  KEY `fk_section_term` (`term_no`),
  KEY `fk_section_lecturer` (`lecturer_no`),
  CONSTRAINT `fk_section_course` FOREIGN KEY (`course_no`) REFERENCES `courses` (`course_no`),
  CONSTRAINT `fk_section_lecturer` FOREIGN KEY (`lecturer_no`) REFERENCES `lecturers` (`person_no`),
  CONSTRAINT `fk_section_term` FOREIGN KEY (`term_no`) REFERENCES `academic_terms` (`term_no`)
) ENGINE=InnoDB AUTO_INCREMENT=7 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_sections`
--

LOCK TABLES `course_sections` WRITE;
/*!40000 ALTER TABLE `course_sections` DISABLE KEYS */;
INSERT INTO `course_sections` VALUES (1,1,1,2,60),(2,2,1,2,60),(3,3,2,2,45),(4,4,2,2,45),(5,5,1,3,70),(6,4,3,2,45);
/*!40000 ALTER TABLE `course_sections` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `courses`
--

DROP TABLE IF EXISTS `courses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `courses` (
  `course_no` int(11) NOT NULL AUTO_INCREMENT,
  `programme_no` int(11) NOT NULL,
  `course_code` varchar(50) NOT NULL,
  `course_title` varchar(300) NOT NULL,
  `credit_hours` decimal(3,1) NOT NULL,
  `study_level` int(11) NOT NULL,
  `archived_on` date DEFAULT NULL,
  PRIMARY KEY (`course_no`),
  UNIQUE KEY `course_code` (`course_code`),
  KEY `fk_course_programme` (`programme_no`),
  CONSTRAINT `fk_course_programme` FOREIGN KEY (`programme_no`) REFERENCES `programmes` (`programme_no`)
) ENGINE=InnoDB AUTO_INCREMENT=6 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `courses`
--

LOCK TABLES `courses` WRITE;
/*!40000 ALTER TABLE `courses` DISABLE KEYS */;
INSERT INTO `courses` VALUES (1,1,'CSIS 112','Programming Fundamentals',1.0,100,NULL),(2,1,'MATH 143','Discrete Mathematics',1.0,100,NULL),(3,1,'CSIS 261','Database Systems',1.0,200,NULL),(4,1,'CSIS 275','Object-Oriented Design',1.0,200,NULL),(5,3,'BUSA 118','Principles of Management',1.0,100,NULL);
/*!40000 ALTER TABLE `courses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `degree_classifications`
--

DROP TABLE IF EXISTS `degree_classifications`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `degree_classifications` (
  `class_title` varchar(50) NOT NULL,
  `minimum_gpa` decimal(3,2) NOT NULL,
  PRIMARY KEY (`class_title`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `degree_classifications`
--

LOCK TABLES `degree_classifications` WRITE;
/*!40000 ALTER TABLE `degree_classifications` DISABLE KEYS */;
INSERT INTO `degree_classifications` VALUES ('First Class',3.60),('Second Class Lower',2.50),('Second Class Upper',3.00),('Third Class',2.00);
/*!40000 ALTER TABLE `degree_classifications` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `departments`
--

DROP TABLE IF EXISTS `departments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `departments` (
  `department_no` int(11) NOT NULL AUTO_INCREMENT,
  `department_name` varchar(200) NOT NULL,
  `archived_on` date DEFAULT NULL,
  PRIMARY KEY (`department_no`),
  UNIQUE KEY `department_name` (`department_name`)
) ENGINE=InnoDB AUTO_INCREMENT=8 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `departments`
--

LOCK TABLES `departments` WRITE;
/*!40000 ALTER TABLE `departments` DISABLE KEYS */;
INSERT INTO `departments` VALUES (1,'Computer Science and Information Systems',NULL),(2,'Business Administration',NULL),(3,'Engineering',NULL),(4,'Economics',NULL),(5,'Executive Education',NULL),(6,'Humanities and Social Sciences',NULL),(7,'Law',NULL);
/*!40000 ALTER TABLE `departments` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `fee_ledger`
--

DROP TABLE IF EXISTS `fee_ledger`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `fee_ledger` (
  `ledger_no` int(11) NOT NULL AUTO_INCREMENT,
  `student_no` int(11) NOT NULL,
  `term_no` int(11) NOT NULL,
  `amount_billed` decimal(10,2) NOT NULL,
  `amount_settled` decimal(10,2) NOT NULL DEFAULT 0.00,
  `last_payment_on` date DEFAULT NULL,
  PRIMARY KEY (`ledger_no`),
  UNIQUE KEY `uq_fee_line` (`student_no`,`term_no`),
  KEY `fk_fee_term` (`term_no`),
  CONSTRAINT `fk_fee_student` FOREIGN KEY (`student_no`) REFERENCES `students` (`person_no`),
  CONSTRAINT `fk_fee_term` FOREIGN KEY (`term_no`) REFERENCES `academic_terms` (`term_no`)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fee_ledger`
--

LOCK TABLES `fee_ledger` WRITE;
/*!40000 ALTER TABLE `fee_ledger` DISABLE KEYS */;
INSERT INTO `fee_ledger` VALUES (1,4,3,4200.00,4200.00,'2026-09-02'),(2,5,3,4200.00,2500.00,'2026-09-10'),(3,6,3,4200.00,0.00,NULL);
/*!40000 ALTER TABLE `fee_ledger` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `grade_entries`
--

DROP TABLE IF EXISTS `grade_entries`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `grade_entries` (
  `entry_no` int(11) NOT NULL AUTO_INCREMENT,
  `registration_no` int(11) NOT NULL,
  `raw_score` decimal(5,2) NOT NULL,
  `letter_awarded` varchar(2) NOT NULL DEFAULT 'E',
  `points_awarded` decimal(3,2) NOT NULL DEFAULT 0.00,
  `workflow_state` enum('Draft','Submitted','Approved') NOT NULL DEFAULT 'Draft',
  `entered_by` int(11) NOT NULL,
  `approved_by` int(11) DEFAULT NULL,
  `last_changed_by` int(11) DEFAULT NULL,
  `last_changed_at` datetime NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(),
  PRIMARY KEY (`entry_no`),
  UNIQUE KEY `registration_no` (`registration_no`),
  KEY `fk_grade_enterer` (`entered_by`),
  KEY `fk_grade_approver` (`approved_by`),
  KEY `fk_grade_changer` (`last_changed_by`),
  CONSTRAINT `fk_grade_approver` FOREIGN KEY (`approved_by`) REFERENCES `login_accounts` (`account_no`),
  CONSTRAINT `fk_grade_changer` FOREIGN KEY (`last_changed_by`) REFERENCES `login_accounts` (`account_no`),
  CONSTRAINT `fk_grade_enterer` FOREIGN KEY (`entered_by`) REFERENCES `login_accounts` (`account_no`),
  CONSTRAINT `fk_grade_registration` FOREIGN KEY (`registration_no`) REFERENCES `course_registrations` (`registration_no`),
  CONSTRAINT `chk_score_range` CHECK (`raw_score` between 0 and 100)
) ENGINE=InnoDB AUTO_INCREMENT=40 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grade_entries`
--

LOCK TABLES `grade_entries` WRITE;
/*!40000 ALTER TABLE `grade_entries` DISABLE KEYS */;
INSERT INTO `grade_entries` VALUES (1,1,87.00,'A',4.00,'Approved',2,1,2,'2026-12-05 15:03:18'),(2,2,78.00,'B+',3.50,'Approved',2,1,2,'2026-12-05 15:03:18'),(3,3,92.00,'A',4.00,'Approved',2,1,2,'2026-12-05 15:03:18'),(4,4,81.00,'A',4.00,'Submitted',2,NULL,2,'2026-12-05 15:03:18'),(5,5,64.00,'C',2.00,'Approved',2,1,2,'2026-12-05 15:03:18'),(6,6,71.00,'B',3.00,'Approved',2,1,2,'2026-12-05 15:03:18'),(7,7,55.00,'D+',1.50,'Draft',2,NULL,2,'2026-12-05 15:03:18'),(8,8,68.00,'C+',2.50,'Approved',3,1,3,'2026-12-05 15:03:18'),(9,21,85.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(10,22,82.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(11,23,88.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(12,24,81.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(13,13,86.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(14,14,90.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(15,15,83.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(16,16,84.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(17,33,80.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(18,34,76.00,'B+',3.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(19,35,72.00,'B',3.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(20,36,77.00,'B+',3.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(21,9,71.00,'B',3.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(22,10,66.00,'C+',2.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(23,11,62.00,'C',2.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(24,12,74.00,'B',3.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(25,25,62.00,'C',2.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(26,26,63.00,'C',2.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(27,27,66.00,'C+',2.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(28,28,67.00,'C+',2.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(29,17,88.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(30,18,91.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(31,19,84.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(32,20,87.00,'A',4.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(33,29,75.00,'B+',3.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(34,30,77.00,'B+',3.50,'Approved',2,1,1,'2026-12-07 09:49:54'),(35,31,72.00,'B',3.00,'Approved',2,1,1,'2026-12-07 09:49:54'),(36,32,70.00,'B',3.00,'Approved',2,1,1,'2026-12-07 09:49:54');
/*!40000 ALTER TABLE `grade_entries` ENABLE KEYS */;
UNLOCK TABLES;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER before_grade_entry_insert BEFORE INSERT ON grade_entries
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
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER after_grade_entry_insert AFTER INSERT ON grade_entries
FOR EACH ROW
  INSERT INTO grade_revisions (entry_no, score_before, score_after, state_before, state_after, changed_by)
  VALUES (NEW.entry_no, NULL, NEW.raw_score, NULL, NEW.workflow_state, NEW.last_changed_by) */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER before_grade_entry_update BEFORE UPDATE ON grade_entries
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
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER after_grade_entry_update AFTER UPDATE ON grade_entries
FOR EACH ROW
BEGIN
  IF NEW.raw_score <> OLD.raw_score OR NEW.workflow_state <> OLD.workflow_state THEN
    INSERT INTO grade_revisions (entry_no, score_before, score_after, state_before, state_after, changed_by)
    VALUES (NEW.entry_no, OLD.raw_score, NEW.raw_score, OLD.workflow_state, NEW.workflow_state, NEW.last_changed_by);
  END IF;
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Table structure for table `grade_revisions`
--

DROP TABLE IF EXISTS `grade_revisions`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `grade_revisions` (
  `revision_no` int(11) NOT NULL AUTO_INCREMENT,
  `entry_no` int(11) NOT NULL,
  `score_before` decimal(5,2) DEFAULT NULL,
  `score_after` decimal(5,2) NOT NULL,
  `state_before` enum('Draft','Submitted','Approved') DEFAULT NULL,
  `state_after` enum('Draft','Submitted','Approved') NOT NULL,
  `changed_by` int(11) DEFAULT NULL,
  `changed_at` datetime NOT NULL DEFAULT current_timestamp(),
  PRIMARY KEY (`revision_no`),
  KEY `fk_revision_entry` (`entry_no`),
  KEY `fk_revision_changer` (`changed_by`),
  CONSTRAINT `fk_revision_changer` FOREIGN KEY (`changed_by`) REFERENCES `login_accounts` (`account_no`),
  CONSTRAINT `fk_revision_entry` FOREIGN KEY (`entry_no`) REFERENCES `grade_entries` (`entry_no`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=93 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grade_revisions`
--

LOCK TABLES `grade_revisions` WRITE;
/*!40000 ALTER TABLE `grade_revisions` DISABLE KEYS */;
INSERT INTO `grade_revisions` VALUES (1,1,NULL,87.00,NULL,'Approved',2,'2026-12-05 15:03:18'),(2,2,NULL,78.00,NULL,'Approved',2,'2026-12-05 15:03:18'),(3,3,NULL,92.00,NULL,'Approved',2,'2026-12-05 15:03:18'),(4,4,NULL,81.00,NULL,'Submitted',2,'2026-12-05 15:03:18'),(5,5,NULL,64.00,NULL,'Approved',2,'2026-12-05 15:03:18'),(6,6,NULL,71.00,NULL,'Approved',2,'2026-12-05 15:03:18'),(7,7,NULL,55.00,NULL,'Draft',2,'2026-12-05 15:03:18'),(8,8,NULL,68.00,NULL,'Approved',3,'2026-12-05 15:03:18'),(9,9,NULL,85.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(10,10,NULL,82.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(11,11,NULL,88.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(12,12,NULL,81.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(13,13,NULL,86.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(14,14,NULL,90.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(15,15,NULL,83.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(16,16,NULL,84.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(17,17,NULL,80.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(18,18,NULL,76.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(19,19,NULL,72.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(20,20,NULL,77.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(21,21,NULL,71.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(22,22,NULL,66.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(23,23,NULL,62.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(24,24,NULL,74.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(25,25,NULL,62.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(26,26,NULL,63.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(27,27,NULL,66.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(28,28,NULL,67.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(29,29,NULL,88.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(30,30,NULL,91.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(31,31,NULL,84.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(32,32,NULL,87.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(33,33,NULL,75.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(34,34,NULL,77.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(35,35,NULL,72.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(36,36,NULL,70.00,NULL,'Draft',2,'2026-12-07 09:49:54'),(37,21,71.00,71.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(38,22,66.00,66.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(39,23,62.00,62.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(40,24,74.00,74.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(41,13,86.00,86.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(42,14,90.00,90.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(43,15,83.00,83.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(44,16,84.00,84.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(45,29,88.00,88.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(46,30,91.00,91.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(47,31,84.00,84.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(48,32,87.00,87.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(49,9,85.00,85.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(50,10,82.00,82.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(51,11,88.00,88.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(52,12,81.00,81.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(53,25,62.00,62.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(54,26,63.00,63.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(55,27,66.00,66.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(56,28,67.00,67.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(57,33,75.00,75.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(58,34,77.00,77.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(59,35,72.00,72.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(60,36,70.00,70.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(61,17,80.00,80.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(62,18,76.00,76.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(63,19,72.00,72.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(64,20,77.00,77.00,'Draft','Submitted',2,'2026-12-07 09:49:54'),(65,21,71.00,71.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(66,22,66.00,66.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(67,23,62.00,62.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(68,24,74.00,74.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(69,13,86.00,86.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(70,14,90.00,90.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(71,15,83.00,83.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(72,16,84.00,84.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(73,29,88.00,88.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(74,30,91.00,91.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(75,31,84.00,84.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(76,32,87.00,87.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(77,9,85.00,85.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(78,10,82.00,82.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(79,11,88.00,88.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(80,12,81.00,81.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(81,25,62.00,62.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(82,26,63.00,63.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(83,27,66.00,66.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(84,28,67.00,67.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(85,33,75.00,75.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(86,34,77.00,77.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(87,35,72.00,72.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(88,36,70.00,70.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(89,17,80.00,80.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(90,18,76.00,76.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(91,19,72.00,72.00,'Submitted','Approved',1,'2026-12-07 09:49:54'),(92,20,77.00,77.00,'Submitted','Approved',1,'2026-12-07 09:49:54');
/*!40000 ALTER TABLE `grade_revisions` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `grading_bands`
--

DROP TABLE IF EXISTS `grading_bands`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `grading_bands` (
  `band_letter` varchar(2) NOT NULL,
  `minimum_score` decimal(5,2) NOT NULL,
  `band_points` decimal(3,2) NOT NULL,
  PRIMARY KEY (`band_letter`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grading_bands`
--

LOCK TABLES `grading_bands` WRITE;
/*!40000 ALTER TABLE `grading_bands` DISABLE KEYS */;
INSERT INTO `grading_bands` VALUES ('A',80.00,4.00),('B',70.00,3.00),('B+',75.00,3.50),('C',60.00,2.00),('C+',65.00,2.50),('D',50.00,1.00),('D+',55.00,1.50),('E',0.00,0.00);
/*!40000 ALTER TABLE `grading_bands` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `index_counters`
--

DROP TABLE IF EXISTS `index_counters`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `index_counters` (
  `intake_year` int(11) NOT NULL,
  `programme_no` int(11) NOT NULL,
  `last_sequence` int(11) NOT NULL,
  PRIMARY KEY (`intake_year`,`programme_no`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `index_counters`
--

LOCK TABLES `index_counters` WRITE;
/*!40000 ALTER TABLE `index_counters` DISABLE KEYS */;
INSERT INTO `index_counters` VALUES (2024,1,2),(2025,2,1),(2025,3,1);
/*!40000 ALTER TABLE `index_counters` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `lecturers`
--

DROP TABLE IF EXISTS `lecturers`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `lecturers` (
  `person_no` int(11) NOT NULL,
  `staff_code` varchar(20) NOT NULL,
  `department_no` int(11) NOT NULL,
  `academic_rank` varchar(100) DEFAULT NULL,
  `highest_qualification` varchar(200) DEFAULT NULL,
  `hired_on` date DEFAULT NULL,
  `contract_type` enum('Full-time','Part-time','Contract') NOT NULL DEFAULT 'Full-time',
  PRIMARY KEY (`person_no`),
  UNIQUE KEY `staff_code` (`staff_code`),
  KEY `fk_lecturer_department` (`department_no`),
  CONSTRAINT `fk_lecturer_department` FOREIGN KEY (`department_no`) REFERENCES `departments` (`department_no`),
  CONSTRAINT `fk_lecturer_person` FOREIGN KEY (`person_no`) REFERENCES `people` (`person_no`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `lecturers`
--

LOCK TABLES `lecturers` WRITE;
/*!40000 ALTER TABLE `lecturers` DISABLE KEYS */;
INSERT INTO `lecturers` VALUES (2,'LC-014',1,'Senior Lecturer','PhD Computer Science','2019-08-15','Full-time'),(3,'LC-027',2,'Lecturer','MBA','2021-01-10','Full-time');
/*!40000 ALTER TABLE `lecturers` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `login_accounts`
--

DROP TABLE IF EXISTS `login_accounts`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `login_accounts` (
  `account_no` int(11) NOT NULL AUTO_INCREMENT,
  `person_no` int(11) NOT NULL,
  `username` varchar(100) NOT NULL,
  `password_salt` char(16) NOT NULL,
  `password_digest` char(64) NOT NULL,
  `access_role` enum('Admin','Lecturer','Student') NOT NULL,
  `account_enabled` tinyint(1) NOT NULL DEFAULT 1,
  `failed_attempts` int(11) NOT NULL DEFAULT 0,
  `locked_until` datetime DEFAULT NULL,
  `last_signed_in` datetime DEFAULT NULL,
  PRIMARY KEY (`account_no`),
  UNIQUE KEY `person_no` (`person_no`),
  UNIQUE KEY `username` (`username`),
  CONSTRAINT `fk_account_person` FOREIGN KEY (`person_no`) REFERENCES `people` (`person_no`) ON DELETE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `login_accounts`
--

LOCK TABLES `login_accounts` WRITE;
/*!40000 ALTER TABLE `login_accounts` DISABLE KEYS */;
INSERT INTO `login_accounts` VALUES (1,1,'m.owusu','325bc45dd8e28ad7','8516144e80f91d1cecd3d73b02e195e4975990c51537f83d554dced2bb6a76f3','Admin',1,0,NULL,'2026-12-06 22:02:17'),(2,2,'l.kamanzi','fcc0abca7ae58fd2','b6dd6190de19ce9b9aba63f6201959630460acf49cea992fa5a68d9b782ee6e5','Lecturer',1,0,NULL,'2026-12-06 23:09:41'),(3,3,'k.adjei','2b94447111b8272c','2ccc720a2fe60caf02a1a49e8533cca389fd0c433368ff2d34ade37e2ff84639','Lecturer',1,0,NULL,NULL),(4,4,'i.uwimana','1b397ca2e4148bd1','3f90bcbbd556660f2bb8dfb7d36df1b865e0fe0bb2e74861b9c31e3c96d8477a','Student',1,0,NULL,NULL);
/*!40000 ALTER TABLE `login_accounts` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `people`
--

DROP TABLE IF EXISTS `people`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `people` (
  `person_no` int(11) NOT NULL AUTO_INCREMENT,
  `given_name` varchar(100) NOT NULL,
  `surname` varchar(100) NOT NULL,
  `middle_names` varchar(100) DEFAULT NULL,
  `born_on` date NOT NULL,
  `sex` enum('Female','Male','Other') NOT NULL,
  `nationality` varchar(100) DEFAULT NULL,
  `email_address` varchar(150) NOT NULL,
  `phone_number` varchar(30) DEFAULT NULL,
  `home_address` varchar(255) DEFAULT NULL,
  `photo_file` varchar(255) DEFAULT NULL,
  `date_recorded` timestamp NOT NULL DEFAULT current_timestamp(),
  PRIMARY KEY (`person_no`),
  UNIQUE KEY `email_address` (`email_address`),
  KEY `idx_people_surname` (`surname`,`given_name`)
) ENGINE=InnoDB AUTO_INCREMENT=23 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `people`
--

LOCK TABLES `people` WRITE;
/*!40000 ALTER TABLE `people` DISABLE KEYS */;
INSERT INTO `people` VALUES (1,'Mavis','Owusu-Ansah',NULL,'1988-04-12','Female','Ghanaian','m.owusu@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(2,'Laetitia','Kamanzi',NULL,'1981-09-23','Female','Rwandan','l.kamanzi@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(3,'Kwesi','Adjei-Boateng',NULL,'1979-02-17','Male','Ghanaian','k.adjei@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(4,'Ines','Uwimana',NULL,'2005-06-14','Female','Rwandan','i.uwimana@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(5,'Kofi','Mensah-Tetteh',NULL,'2004-11-02','Male','Ghanaian','k.mensah@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(6,'Zainab','Bello',NULL,'2005-01-29','Female','Nigerian','z.bello@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(7,'Tendai','Moyo',NULL,'2004-08-19','Male','Zimbabwean','t.moyo@uarms.test',NULL,NULL,NULL,'2026-12-05 15:03:18'),(8,'Kofi','Mensah',NULL,'2005-03-14','Male',NULL,'kofi.mensah@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(9,'Ama','Sarpong',NULL,'2005-07-02','Female',NULL,'ama.sarpong@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(10,'Yaw','Boateng',NULL,'2005-11-21','Male',NULL,'yaw.boateng@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(11,'Akosua','Darko',NULL,'2005-01-30','Female',NULL,'akosua.darko@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(12,'Kwesi','Appiah',NULL,'2005-09-09','Male',NULL,'kwesi.appiah@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(13,'Efua','Asante',NULL,'2006-04-18','Female',NULL,'efua.asante@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(14,'Nana','Agyeman',NULL,'2006-08-05','Male',NULL,'nana.agyeman@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(15,'Eric','Mugisha',NULL,'2007-02-11','Male',NULL,'eric.mugisha@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(16,'Aline','Uwase',NULL,'2007-05-27','Female',NULL,'aline.uwase@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(17,'Jean','Habimana',NULL,'2007-10-03','Male',NULL,'jean.habimana@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(18,'Grace','Mukamana',NULL,'2007-12-15','Female',NULL,'grace.mukamana@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54'),(19,'Kwame','Osei',NULL,'2007-06-24','Male',NULL,'kwame.osei@demo.test',NULL,NULL,NULL,'2026-12-07 09:49:54');
/*!40000 ALTER TABLE `people` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `programmes`
--

DROP TABLE IF EXISTS `programmes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `programmes` (
  `programme_no` int(11) NOT NULL AUTO_INCREMENT,
  `department_no` int(11) NOT NULL,
  `programme_code` varchar(10) NOT NULL,
  `programme_name` varchar(200) NOT NULL,
  `award_type` enum('BSc','BA','LLB','MSc','MA','PhD') NOT NULL,
  `credits_to_graduate` decimal(4,1) NOT NULL DEFAULT 33.5,
  `archived_on` date DEFAULT NULL,
  PRIMARY KEY (`programme_no`),
  UNIQUE KEY `programme_code` (`programme_code`),
  UNIQUE KEY `programme_name` (`programme_name`),
  KEY `fk_programme_department` (`department_no`),
  CONSTRAINT `fk_programme_department` FOREIGN KEY (`department_no`) REFERENCES `departments` (`department_no`)
) ENGINE=InnoDB AUTO_INCREMENT=12 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programmes`
--

LOCK TABLES `programmes` WRITE;
/*!40000 ALTER TABLE `programmes` DISABLE KEYS */;
INSERT INTO `programmes` VALUES (1,1,'CMP','Computer Science','BSc',4.0,NULL),(2,1,'MIS','Management Information Systems','BSc',33.5,NULL),(3,2,'BUS','Business Administration','BSc',33.5,NULL),(4,3,'EEE','Electrical and Electronic Engineering','BSc',33.5,NULL),(5,4,'ECO','Economics','BSc',33.5,NULL),(6,3,'CEN','Computer Engineering','BSc',33.5,NULL),(7,3,'MEC','Mechanical Engineering','BSc',33.5,NULL),(8,3,'MTR','Mechatronic Engineering','BSc',33.5,NULL),(9,3,'BIE','Biological Engineering','BSc',33.5,NULL),(10,7,'LAW','Law with Public Policy','LLB',33.5,NULL);
/*!40000 ALTER TABLE `programmes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `students`
--

DROP TABLE IF EXISTS `students`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `students` (
  `person_no` int(11) NOT NULL,
  `index_number` char(8) NOT NULL,
  `programme_no` int(11) NOT NULL,
  `intake_year` int(11) NOT NULL,
  `current_level` int(11) NOT NULL DEFAULT 100,
  `standing` enum('Active','Deferred','Graduated','Withdrawn') NOT NULL DEFAULT 'Active',
  `guardian_name` varchar(150) DEFAULT NULL,
  `guardian_phone` varchar(30) DEFAULT NULL,
  `previous_school` varchar(200) DEFAULT NULL,
  PRIMARY KEY (`person_no`),
  UNIQUE KEY `index_number` (`index_number`),
  KEY `fk_student_programme` (`programme_no`),
  CONSTRAINT `fk_student_person` FOREIGN KEY (`person_no`) REFERENCES `people` (`person_no`) ON DELETE CASCADE,
  CONSTRAINT `fk_student_programme` FOREIGN KEY (`programme_no`) REFERENCES `programmes` (`programme_no`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `students`
--

LOCK TABLES `students` WRITE;
/*!40000 ALTER TABLE `students` DISABLE KEYS */;
INSERT INTO `students` VALUES (4,'00012028',1,2024,200,'Active',NULL,NULL,NULL),(5,'00022028',1,2024,200,'Active',NULL,NULL,NULL),(6,'00012029',2,2025,100,'Active',NULL,NULL,NULL),(7,'00022029',3,2025,100,'Active',NULL,NULL,NULL),(8,'01012028',1,2024,300,'Active',NULL,NULL,NULL),(9,'01022028',1,2024,300,'Active',NULL,NULL,NULL),(10,'01032028',1,2024,300,'Active',NULL,NULL,NULL),(11,'01042028',1,2024,300,'Active',NULL,NULL,NULL),(12,'01052028',1,2024,300,'Active',NULL,NULL,NULL),(13,'01012029',1,2025,200,'Active',NULL,NULL,NULL),(14,'01022029',1,2025,200,'Active',NULL,NULL,NULL),(15,'01012030',1,2026,100,'Active',NULL,NULL,NULL),(16,'01022030',1,2026,100,'Active',NULL,NULL,NULL),(17,'01032030',1,2026,100,'Active',NULL,NULL,NULL),(18,'01042030',1,2026,100,'Active',NULL,NULL,NULL),(19,'01052030',1,2026,100,'Active',NULL,NULL,NULL);
/*!40000 ALTER TABLE `students` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Temporary table structure for view `v_approved_results`
--

DROP TABLE IF EXISTS `v_approved_results`;
/*!50001 DROP VIEW IF EXISTS `v_approved_results`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8;
/*!50001 CREATE VIEW `v_approved_results` AS SELECT
 1 AS `student_no`,
  1 AS `index_number`,
  1 AS `term_no`,
  1 AS `academic_year`,
  1 AS `term_label`,
  1 AS `course_code`,
  1 AS `course_title`,
  1 AS `credit_hours`,
  1 AS `raw_score`,
  1 AS `letter_awarded`,
  1 AS `points_awarded` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_graduation_candidates`
--

DROP TABLE IF EXISTS `v_graduation_candidates`;
/*!50001 DROP VIEW IF EXISTS `v_graduation_candidates`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8;
/*!50001 CREATE VIEW `v_graduation_candidates` AS SELECT
 1 AS `student_no`,
  1 AS `index_number`,
  1 AS `student_name`,
  1 AS `programme_name`,
  1 AS `credits_earned`,
  1 AS `cumulative_gpa`,
  1 AS `degree_class` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_student_standing`
--

DROP TABLE IF EXISTS `v_student_standing`;
/*!50001 DROP VIEW IF EXISTS `v_student_standing`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8;
/*!50001 CREATE VIEW `v_student_standing` AS SELECT
 1 AS `student_no`,
  1 AS `index_number`,
  1 AS `credits_attempted`,
  1 AS `credits_earned`,
  1 AS `cumulative_gpa` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_transcript_lines`
--

DROP TABLE IF EXISTS `v_transcript_lines`;
/*!50001 DROP VIEW IF EXISTS `v_transcript_lines`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8;
/*!50001 CREATE VIEW `v_transcript_lines` AS SELECT
 1 AS `student_no`,
  1 AS `index_number`,
  1 AS `student_name`,
  1 AS `academic_year`,
  1 AS `term_label`,
  1 AS `course_code`,
  1 AS `course_title`,
  1 AS `credit_hours`,
  1 AS `raw_score`,
  1 AS `letter_awarded`,
  1 AS `points_awarded` */;
SET character_set_client = @saved_cs_client;

--
-- Dumping routines for database 'uarms'
--
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
/*!50003 DROP FUNCTION IF EXISTS `issue_index_number` */;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
DELIMITER ;;
CREATE DEFINER=`root`@`localhost` FUNCTION `issue_index_number`(programme_in INT, intake_in INT) RETURNS char(8) CHARSET utf8mb4 COLLATE utf8mb4_general_ci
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
END ;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'NO_ZERO_IN_DATE,NO_ZERO_DATE,NO_ENGINE_SUBSTITUTION' */ ;
/*!50003 DROP PROCEDURE IF EXISTS `note_login_attempt` */;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = cp850 */ ;
/*!50003 SET character_set_results = cp850 */ ;
/*!50003 SET collation_connection  = cp850_general_ci */ ;
DELIMITER ;;
CREATE DEFINER=`root`@`localhost` PROCEDURE `note_login_attempt`(IN p_username VARCHAR(100), IN p_succeeded TINYINT)
BEGIN
  IF p_succeeded = 1 THEN
    UPDATE login_accounts
       SET failed_attempts = 0, locked_until = NULL, last_signed_in = NOW()
     WHERE username = p_username;
  ELSE
    
    UPDATE login_accounts
       SET failed_attempts = failed_attempts + 1,
           locked_until = IF(failed_attempts >= 5, DATE_ADD(NOW(), INTERVAL 15 MINUTE), locked_until)
     WHERE username = p_username;
  END IF;
END ;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Current Database: `uarms`
--

USE `uarms`;

--
-- Final view structure for view `v_approved_results`
--

/*!50001 DROP VIEW IF EXISTS `v_approved_results`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = cp850 */;
/*!50001 SET character_set_results     = cp850 */;
/*!50001 SET collation_connection      = cp850_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_approved_results` AS select `s`.`person_no` AS `student_no`,`s`.`index_number` AS `index_number`,`t`.`term_no` AS `term_no`,`t`.`academic_year` AS `academic_year`,`t`.`term_label` AS `term_label`,`c`.`course_code` AS `course_code`,`c`.`course_title` AS `course_title`,`c`.`credit_hours` AS `credit_hours`,`g`.`raw_score` AS `raw_score`,`g`.`letter_awarded` AS `letter_awarded`,`g`.`points_awarded` AS `points_awarded` from (((((`grade_entries` `g` join `course_registrations` `r` on(`r`.`registration_no` = `g`.`registration_no`)) join `students` `s` on(`s`.`person_no` = `r`.`student_no`)) join `course_sections` `cs` on(`cs`.`section_no` = `r`.`section_no`)) join `courses` `c` on(`c`.`course_no` = `cs`.`course_no`)) join `academic_terms` `t` on(`t`.`term_no` = `cs`.`term_no`)) where `g`.`workflow_state` = 'Approved' and `r`.`registration_status` = 'Registered' */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_graduation_candidates`
--

/*!50001 DROP VIEW IF EXISTS `v_graduation_candidates`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = cp850 */;
/*!50001 SET character_set_results     = cp850 */;
/*!50001 SET collation_connection      = cp850_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_graduation_candidates` AS select `st`.`person_no` AS `student_no`,`st`.`index_number` AS `index_number`,concat(`p`.`given_name`,' ',`p`.`surname`) AS `student_name`,`pr`.`programme_name` AS `programme_name`,`sd`.`credits_earned` AS `credits_earned`,`sd`.`cumulative_gpa` AS `cumulative_gpa`,(select `dc`.`class_title` from `degree_classifications` `dc` where `dc`.`minimum_gpa` <= `sd`.`cumulative_gpa` order by `dc`.`minimum_gpa` desc limit 1) AS `degree_class` from (((`v_student_standing` `sd` join `students` `st` on(`st`.`person_no` = `sd`.`student_no`)) join `people` `p` on(`p`.`person_no` = `st`.`person_no`)) join `programmes` `pr` on(`pr`.`programme_no` = `st`.`programme_no`)) where `st`.`standing` = 'Active' and `sd`.`credits_earned` >= `pr`.`credits_to_graduate` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_student_standing`
--

/*!50001 DROP VIEW IF EXISTS `v_student_standing`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = cp850 */;
/*!50001 SET character_set_results     = cp850 */;
/*!50001 SET collation_connection      = cp850_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_student_standing` AS select `v_approved_results`.`student_no` AS `student_no`,`v_approved_results`.`index_number` AS `index_number`,sum(`v_approved_results`.`credit_hours`) AS `credits_attempted`,sum(case when `v_approved_results`.`points_awarded` > 0 then `v_approved_results`.`credit_hours` else 0 end) AS `credits_earned`,round(sum(`v_approved_results`.`points_awarded` * `v_approved_results`.`credit_hours`) / sum(`v_approved_results`.`credit_hours`),2) AS `cumulative_gpa` from `v_approved_results` group by `v_approved_results`.`student_no`,`v_approved_results`.`index_number` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_transcript_lines`
--

/*!50001 DROP VIEW IF EXISTS `v_transcript_lines`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = cp850 */;
/*!50001 SET character_set_results     = cp850 */;
/*!50001 SET collation_connection      = cp850_general_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_transcript_lines` AS select `r`.`student_no` AS `student_no`,`r`.`index_number` AS `index_number`,concat(`p`.`given_name`,' ',`p`.`surname`) AS `student_name`,`r`.`academic_year` AS `academic_year`,`r`.`term_label` AS `term_label`,`r`.`course_code` AS `course_code`,`r`.`course_title` AS `course_title`,`r`.`credit_hours` AS `credit_hours`,`r`.`raw_score` AS `raw_score`,`r`.`letter_awarded` AS `letter_awarded`,`r`.`points_awarded` AS `points_awarded` from (`v_approved_results` `r` join `people` `p` on(`p`.`person_no` = `r`.`student_no`)) */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2026-12-07 10:44:51

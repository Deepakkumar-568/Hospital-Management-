-- =====================================================================
-- Hospital Management System - Database Schema
-- Database: hospital_management
-- Description: MySQL database script containing schema and seed data
-- =====================================================================

-- Step 1: Create Database if it does not already exist
CREATE DATABASE IF NOT EXISTS hospital_management;
USE hospital_management;

-- Step 2: Drop existing tables if re-initializing (child table first)
DROP TABLE IF EXISTS appointments;
DROP TABLE IF EXISTS patients;
DROP TABLE IF EXISTS doctors;

-- ---------------------------------------------------------------------
-- Table 1: patients
-- Stores details of patients admitted or visiting the hospital
-- ---------------------------------------------------------------------
CREATE TABLE patients (
    patient_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    age INT NOT NULL,
    gender VARCHAR(20) NOT NULL,
    phone VARCHAR(20) NOT NULL,
    disease VARCHAR(150) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ---------------------------------------------------------------------
-- Table 2: doctors
-- Stores details of hospital doctors and their specializations
-- ---------------------------------------------------------------------
CREATE TABLE doctors (
    doctor_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    specialization VARCHAR(100) NOT NULL,
    phone VARCHAR(20) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ---------------------------------------------------------------------
-- Table 3: appointments
-- Stores scheduled appointments linking patients and doctors
-- Demonstrates Foreign Keys with ON DELETE CASCADE
-- ---------------------------------------------------------------------
CREATE TABLE appointments (
    appointment_id INT AUTO_INCREMENT PRIMARY KEY,
    patient_id INT NOT NULL,
    doctor_id INT NOT NULL,
    appointment_date DATE NOT NULL,
    status ENUM('Booked', 'Cancelled') NOT NULL DEFAULT 'Booked',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_patient FOREIGN KEY (patient_id) 
        REFERENCES patients(patient_id) 
        ON DELETE CASCADE 
        ON UPDATE CASCADE,
    CONSTRAINT fk_doctor FOREIGN KEY (doctor_id) 
        REFERENCES doctors(doctor_id) 
        ON DELETE CASCADE 
        ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- =====================================================================
-- Sample Seed Data (For testing and demonstration purposes)
-- =====================================================================

-- Insert sample doctors
INSERT INTO doctors (name, specialization, phone) VALUES
('Dr. Rajesh Sharma', 'Cardiology', '+91 98765 43210'),
('Dr. Ananya Verma', 'Neurology', '+91 98123 45678'),
('Dr. Vikram Patel', 'Orthopedics', '+91 98234 56789'),
('Dr. Sneha Reddy', 'Pediatrics', '+91 98345 67890'),
('Dr. Amit Gupta', 'General Medicine', '+91 98456 78901');

-- Insert sample patients
INSERT INTO patients (name, age, gender, phone, disease) VALUES
('Ramesh Kumar', 45, 'Male', '+91 91234 56789', 'Hypertension'),
('Priya Singh', 28, 'Female', '+91 92345 67890', 'Migraine'),
('Suresh Nair', 60, 'Male', '+91 93456 78901', 'Joint Pain'),
('Kavita Mehta', 8, 'Female', '+91 94567 89012', 'Viral Fever'),
('Manoj Joshi', 35, 'Male', '+91 95678 90123', 'Type 2 Diabetes');

-- Insert sample appointments
INSERT INTO appointments (patient_id, doctor_id, appointment_date, status) VALUES
(1, 1, '2026-11-25', 'Booked'),
(2, 2, '2026-11-26', 'Booked'),
(3, 3, '2026-11-27', 'Cancelled'),
(4, 4, '2026-11-28', 'Booked'),
(5, 5, '2026-11-29', 'Booked');

-- Verification query
SELECT 'Database initialized successfully!' AS Status;

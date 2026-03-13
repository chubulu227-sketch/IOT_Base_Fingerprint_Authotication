-- Create Database
CREATE DATABASE IF NOT EXISTS library_db;

-- Use Database
USE library_db;

-- Create Table
CREATE TABLE IF NOT EXISTS registrations (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    roll VARCHAR(50) NOT NULL,
    mobile VARCHAR(15),
    button_code VARCHAR(20),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

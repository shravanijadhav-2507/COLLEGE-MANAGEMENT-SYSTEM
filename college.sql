
CREATE DATABASE IF NOT EXISTS college;

USE college;



CREATE TABLE IF NOT EXISTS employee (

    id INT PRIMARY KEY,

    name VARCHAR(50) NOT NULL,

    dept_id INT,

    address VARCHAR(100),

    post VARCHAR(30),

    age INT,

    salary INT,

    phone VARCHAR(10)

) ENGINE=InnoDB;



CREATE TABLE IF NOT EXISTS course (

    id INT PRIMARY KEY,

    name VARCHAR(50) NOT NULL,

    duration_months INT,

    fees INT,

    teacher_id INT,

    CONSTRAINT fk_course_employee
        FOREIGN KEY (teacher_id)
        REFERENCES employee(id)
        ON UPDATE CASCADE
        ON DELETE RESTRICT

) ENGINE=InnoDB;



CREATE TABLE IF NOT EXISTS student (

    id INT PRIMARY KEY,

    name VARCHAR(50) NOT NULL,

    phone VARCHAR(10),

    year INT,

    course_id INT,

    CONSTRAINT fk_student_course
        FOREIGN KEY (course_id)
        REFERENCES course(id)
        ON UPDATE CASCADE
        ON DELETE RESTRICT

) ENGINE=InnoDB;



CREATE USER IF NOT EXISTS
'collegeuser'@'localhost'
IDENTIFIED BY 'college123';

CREATE USER IF NOT EXISTS
'collegeuser'@'127.0.0.1'
IDENTIFIED BY 'college123';



GRANT ALL PRIVILEGES ON college.*
TO 'collegeuser'@'localhost';

GRANT ALL PRIVILEGES ON college.*
TO 'collegeuser'@'127.0.0.1';

FLUSH PRIVILEGES;



SHOW TABLES;
# COLLEGE-MANAGEMENT-SYSTEM
A college management system designed to manage college employees,student records,and courses,with integrated CRUD(create ,read,update,delete) operations and SQL Database Integration...

A menu-driven College Management System developed using the C programming language and MySQL database. This project helps manage employee, student, and course records through a simple command-line interface.

Features

1. Employee Management

- Add new employees
- View all employees
- Search employees by ID
- Update employee details
- Delete employee records

2. Course Management

- Add new courses
- View all courses
- Search courses
- Update course details
- Delete courses
- Assign teachers to courses

3. Student Management

- Add new students
- View all students
- Search students
- Update student details
- Delete student records
- Assign students to courses

Technologies Used

- Programming Language: C
- Database: MySQL / MariaDB
- Compiler: GCC
- IDE: Visual Studio Code
- Database Connector: MariaDB Connector/C
- Version Control: Git and GitHub

Project Structure

COLLEGE-MANAGEMENT-SYSTEM/
│
├── main.c
├── employee.c
├── student.c
├── course.c
├── college.sql
├── README.md
└── .gitignore

Requirements

Before running this project, install:

1. Windows 10/11
2. Visual Studio Code
3. MSYS2 UCRT64 with GCC
4. MySQL Server or MariaDB Server
5. MariaDB Connector/C

Database Setup

Step 1: Start MySQL Server

Make sure your MySQL or MariaDB server is running.

Step 2: Create the Database

Open MySQL Workbench or your MySQL command-line client.

Execute the SQL script:

SOURCE C:/ems/COLLEGE-MANAGEMENT-SYSTEM/college.sql;

This script creates the "college" database and the required tables:

- employee
- course
- student

It also configures the database user used by the application.

Database Configuration

The application uses the following connection settings:

Setting| Value
Host| 127.0.0.1
Port| 3306
Database| college
Username| collegeuser
Password| college123

Update the connection details in "main.c" if your local database credentials are different.

How to Compile and Run

Step 1: Open MSYS2 UCRT64

Open the MSYS2 UCRT64 terminal.

Step 2: Navigate to the project folder

cd /c/ems/COLLEGE-MANAGEMENT-SYSTEM

Step 3: Compile the project

gcc main.c -o college.exe -I/ucrt64/include/mariadb -L/ucrt64/lib -lmariadb

Step 4: Run the application

./college.exe

If the compiler or runtime cannot find the MariaDB DLL, ensure "/ucrt64/bin" is available in your PATH.

Application Workflow

             COLLEGE MANAGEMENT SYSTEM
                       |
          ---------------------------
          |            |            |
       Employee      Course       Student
      Management   Management   Management
          |            |            |
       Add/View     Add/View     Add/View
       Search       Search       Search
       Update       Update       Update
       Delete       Delete       Delete
          |            |            |
          -------- MySQL Database --------

Database Relationships

- One course can have multiple students.
- An employee can be assigned as a teacher to courses.
- Foreign keys maintain relationships between employee, course, and student records.

Future Enhancements

- Login and authentication system
- Role-based access for administrators
- Better input validation
- Prepared statements for secure database operations
- Graphical user interface
- Student attendance management
- Fee management and report generation

Contributors

Developed as a collaborative academic project.

License

This project is intended for educational and academic purposes.

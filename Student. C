/* Student service: included after course.c; do not add another main(). */

struct Student {
    int id;
    char name[51];
    char phone[11];
    int year;
    int course_id;
};

struct Student students[MAX_RECORDS];
int studentCount = 0;

int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

int courseExists(int id)
{
    return findCourseIndex(id) != -1;
}

void loadStudents(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    studentCount = 0;

    if (!runQuery("SELECT id, name, phone, year, course_id FROM student ORDER BY id"))
        return;

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Could not read students: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && studentCount < MAX_RECORDS) {
        struct Student *s = &students[studentCount];

        s->id = atoi(row[0] ? row[0] : "0");
        snprintf(s->name, sizeof(s->name), "%s", row[1] ? row[1] : "");
        snprintf(s->phone, sizeof(s->phone), "%s", row[2] ? row[2] : "");
        s->year = row[3] ? atoi(row[3]) : 0;
        s->course_id = row[4] ? atoi(row[4]) : 0;
        studentCount++;
    }

    mysql_free_result(result);
}

void addStudent(void)
{
    struct Student s;
    char nameEsc[2 * sizeof(s.name) + 1];
    char phoneEsc[2 * sizeof(s.phone) + 1];
    char query[600];

    printf("Enter Student ID: ");
    s.id = readNumber();

    if (s.id <= 0 || findStudentIndex(s.id) != -1) {
        printf("Invalid or already-existing Student ID.\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(s.name, sizeof(s.name));
    printf("Enter Phone Number: ");
    readLine(s.phone, sizeof(s.phone));
    printf("Enter Academic Year: ");
    s.year = readNumber();
    printf("Enter Course ID: ");
    s.course_id = readNumber();

    if (s.name[0] == '\0' || s.year <= 0) {
        printf("Student name is required and academic year must be positive.\n");
        return;
    }

    if (!courseExists(s.course_id)) {
        printf("Course ID does not exist. Add the course first.\n");
        return;
    }

    escapeSQL(nameEsc, s.name, sizeof(nameEsc));
    escapeSQL(phoneEsc, s.phone, sizeof(phoneEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO student (id,name,phone,year,course_id) "
        "VALUES (%d,'%s','%s',%d,%d)",
        s.id, nameEsc, phoneEsc, s.year, s.course_id);

    if (runQuery(query)) {
        loadStudents();
        printf("Student added successfully.\n");
    }
}

void viewStudents(void)
{
    if (studentCount == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-8s %-25s %-13s %-8s %-10s\n",
           "ID", "NAME", "PHONE", "YEAR", "COURSE ID");

    for (int i = 0; i < studentCount; i++) {
        printf("%-8d %-25.25s %-13s %-8d %-10d\n",
            students[i].id, students[i].name, students[i].phone,
            students[i].year, students[i].course_id);
    }
}

void searchStudent(void)
{
    int id, index;

    printf("Enter Student ID to search: ");
    id = readNumber();
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent ID  : %d\n", students[index].id);
    printf("Name        : %s\n", students[index].name);
    printf("Phone       : %s\n", students[index].phone);
    printf("Year        : %d\n", students[index].year);
    printf("Course ID   : %d\n", students[index].course_id);
}

void updateStudent(void)
{
    int id, index, choice, value;
    char input[51], escaped[2 * sizeof(input) + 1], query[600];

    printf("Enter Student ID to update: ");
    id = readNumber();
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Name\n2. Phone\n3. Academic Year\n4. Course ID\n0. Done\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE student SET name='%s' WHERE id=%d", escaped, id);
                break;
            case 2:
                printf("Enter new phone: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE student SET phone='%s' WHERE id=%d", escaped, id);
                break;
            case 3:
                printf("Enter new academic year: ");
                value = readNumber();
                if (value <= 0) { printf("Academic year must be positive.\n"); continue; }
                snprintf(query, sizeof(query), "UPDATE student SET year=%d WHERE id=%d", value, id);
                break;
            case 4:
                printf("Enter new Course ID: ");
                value = readNumber();
                if (!courseExists(value)) { printf("Course ID does not exist.\n"); continue; }
                snprintf(query, sizeof(query), "UPDATE student SET course_id=%d WHERE id=%d", value, id);
                break;
            case 0:
                continue;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadStudents();
            printf("Student field updated successfully.\n");
        }
    } while (choice != 0);
}

void deleteStudent(void)
{
    int id, index;
    char query[200];

    printf("Enter Student ID to delete: ");
    id = readNumber();
    index = findStudentIndex(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM student WHERE id=%d", id);

    if (runQuery(query)) {
        loadStudents();
        printf("Student deleted successfully.\n");
    }
}

void studentMenu(void)
{
    int choice;

    do {
        printf("\n===== STUDENT SERVICES =====\n");
        printf("1. Add Student\n2. View All Students\n3. Search Student by ID\n");
        printf("4. Update Student\n5. Delete Student\n0. Back to Administration\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

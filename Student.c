struct Student
{
    int id, year, course_id;
    char name[51], phone[11];
};

struct Student students[100];
int studentCount = 0;

int findStudentIndex(int id)
{
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == id)
            return i;
    return -1;
}

void escapeStudentText(char *out, const char *in, int size)
{
    mysql_real_escape_string(conn, out, in, (unsigned long)strlen(in));
}

void loadStudents()
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT id,name,phone,year,course_id FROM student"))
    {
        printf("MySQL error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);
    if (!res)
    {
        printf("MySQL error: %s\n", mysql_error(conn));
        return;
    }

    studentCount = 0;
    while ((row = mysql_fetch_row(res)) != NULL && studentCount < 100)
    {
        struct Student *s = &students[studentCount++];
        s->id = atoi(row[0]);
        snprintf(s->name, sizeof(s->name), "%s", row[1] ? row[1] : "");
        snprintf(s->phone, sizeof(s->phone), "%s", row[2] ? row[2] : "");
        s->year = row[3] ? atoi(row[3]) : 0;
        s->course_id = row[4] ? atoi(row[4]) : 0;
    }
    mysql_free_result(res);
}

void displayStudent(struct Student s)
{
    printf("\nStudent ID: %d\nName: %s\nPhone: %s\nYear: %d\nCourse ID: %d\n",
           s.id, s.name, s.phone, s.year, s.course_id);
}

void addStudent()
{
    struct Student s;
    char name[101], phone[21], query[500];

    printf("Student ID: ");
    scanf("%d", &s.id);
    clearInput();

    if (findStudentIndex(s.id) != -1)
    {
        printf("Student ID already exists.\n");
        return;
    }

    printf("Student name: ");
    readLine(s.name, sizeof(s.name));
    printf("Phone: ");
    readLine(s.phone, sizeof(s.phone));
    printf("Year: ");
    scanf("%d", &s.year);
    clearInput();
    printf("Course ID: ");
    scanf("%d", &s.course_id);
    clearInput();

    if (findCourseIndex(s.course_id) == -1)
    {
        printf("Course with this ID does not exist.\n");
        return;
    }

    escapeStudentText(name, s.name, sizeof(name));
    escapeStudentText(phone, s.phone, sizeof(phone));

    snprintf(query, sizeof(query),
             "INSERT INTO student(id,name,phone,year,course_id) "
             "VALUES(%d,'%s','%s',%d,%d)",
             s.id, name, phone, s.year, s.course_id);

    if (mysql_query(conn, query) == 0)
    {
        if (studentCount < 100)
            students[studentCount++] = s;
        printf("Student added successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void viewStudents()
{
    if (studentCount == 0)
    {
        printf("No students found.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        printf("\n---------------- Student %d ----------------\n", i + 1);
        displayStudent(students[i]);
    }
}

void searchStudent()
{
    int id, index;

    printf("Enter student ID: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);
    if (index == -1)
        printf("Student not found.\n");
    else
        displayStudent(students[index]);
}

void updateStudent()
{
    int id, index, choice, number;
    char value[101], escaped[202], query[500];

    printf("Enter student ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);
    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    do
    {
        printf("\n--- Update Student ---\n");
        printf("1. Name\n2. Phone\n3. Year\n");
        printf("4. Course ID\n0. Done\nChoice: ");
        scanf("%d", &choice);
        clearInput();

        if (choice == 1 || choice == 2)
        {
            printf("Enter new value: ");
            readLine(value, sizeof(value));
            escapeStudentText(escaped, value, sizeof(escaped));

            const char *column = choice == 1 ? "name" : "phone";

            snprintf(query, sizeof(query),
                     "UPDATE student SET %s='%s' WHERE id=%d", column, escaped, id);

            if (mysql_query(conn, query) == 0)
            {
                if (choice == 1)
                    snprintf(students[index].name, sizeof(students[index].name), "%s", value);
                else
                    snprintf(students[index].phone, sizeof(students[index].phone), "%s", value);
                printf("Student updated successfully.\n");
            }
            else
                printf("MySQL error: %s\n", mysql_error(conn));
        }
        else if (choice == 3 || choice == 4)
        {
            printf("Enter new value: ");
            scanf("%d", &number);
            clearInput();

            if (choice == 4 && findCourseIndex(number) == -1)
            {
                printf("Course with this ID does not exist.\n");
                continue;
            }

            const char *column = choice == 3 ? "year" : "course_id";

            snprintf(query, sizeof(query),
                     "UPDATE student SET %s=%d WHERE id=%d", column, number, id);

            if (mysql_query(conn, query) == 0)
            {
                if (choice == 3)
                    students[index].year = number;
                else
                    students[index].course_id = number;
                printf("Student updated successfully.\n");
            }
            else
                printf("MySQL error: %s\n", mysql_error(conn));
        }
        else if (choice != 0)
            printf("Invalid choice.\n");

    } while (choice != 0);
}

void deleteStudent()
{
    int id, index;
    char query[150];

    printf("Enter student ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findStudentIndex(id);
    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM student WHERE id=%d", id);

    if (mysql_query(conn, query) == 0)
    {
        for (int i = index; i < studentCount - 1; i++)
            students[i] = students[i + 1];
        studentCount--;
        printf("Student deleted successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void studentMenu()
{
    int choice;

    do
    {
        printf("\n===== STUDENT SERVICES =====\n");
        printf("1. Add Student\n2. View All Students\n3. Search Student\n");
        printf("4. Update Student\n5. Delete Student\n0. Back\nChoice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Enter a valid number.\n");
            choice = -1;
            continue;
        }
        clearInput();

        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            viewStudents();
            break;
        case 3:
            searchStudent();
            break;
        case 4:
            updateStudent();
            break;
        case 5:
            deleteStudent();
            break;
        case 0:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
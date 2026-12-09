struct Course
{
    int id, duration_months, fees, teacher_id;
    char name[51];
};

struct Course courses[100];
int courseCount = 0;

int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++)
        if (courses[i].id == id)
            return i;
    return -1;
}

void escapeCourseText(char *out, const char *in, int size)
{
    mysql_real_escape_string(conn, out, in, (unsigned long)strlen(in));
}

void loadCourses()
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT id,name,duration_months,fees,teacher_id FROM course"))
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

    courseCount = 0;
    while ((row = mysql_fetch_row(res)) != NULL && courseCount < 100)
    {
        struct Course *c = &courses[courseCount++];
        c->id = atoi(row[0]);
        snprintf(c->name, sizeof(c->name), "%s", row[1] ? row[1] : "");
        c->duration_months = row[2] ? atoi(row[2]) : 0;
        c->fees = row[3] ? atoi(row[3]) : 0;
        c->teacher_id = row[4] ? atoi(row[4]) : 0;
    }
    mysql_free_result(res);
}

void displayCourse(struct Course c)
{
    printf("\nCourse ID: %d\nName: %s\nDuration (months): %d\nFees: %d\nTeacher ID: %d\n",
           c.id, c.name, c.duration_months, c.fees, c.teacher_id);
}

void addCourse()
{
    struct Course c;
    char name[101], query[500];

    printf("Course ID: ");
    scanf("%d", &c.id);
    clearInput();

    if (findCourseIndex(c.id) != -1)
    {
        printf("Course ID already exists.\n");
        return;
    }

    printf("Course name: ");
    readLine(c.name, sizeof(c.name));
    printf("Duration in months: ");
    scanf("%d", &c.duration_months);
    clearInput();
    printf("Fees: ");
    scanf("%d", &c.fees);
    clearInput();
    printf("Teacher employee ID: ");
    scanf("%d", &c.teacher_id);
    clearInput();

    if (findEmployeeIndex(c.teacher_id) == -1)
    {
        printf("Teacher with this employee ID does not exist.\n");
        return;
    }

    escapeCourseText(name, c.name, sizeof(name));

    snprintf(query, sizeof(query),
             "INSERT INTO course(id,name,duration_months,fees,teacher_id) "
             "VALUES(%d,'%s',%d,%d,%d)",
             c.id, name, c.duration_months, c.fees, c.teacher_id);

    if (mysql_query(conn, query) == 0)
    {
        if (courseCount < 100)
            courses[courseCount++] = c;
        printf("Course added successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void viewCourses()
{
    if (courseCount == 0)
    {
        printf("No courses found.\n");
        return;
    }

    for (int i = 0; i < courseCount; i++)
    {
        printf("\n---------------- Course %d ----------------\n", i + 1);
        displayCourse(courses[i]);
    }
}

void searchCourse()
{
    int id, index;

    printf("Enter course ID: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);
    if (index == -1)
        printf("Course not found.\n");
    else
        displayCourse(courses[index]);
}

void updateCourse()
{
    int id, index, choice, number;
    char value[101], escaped[202], query[500];

    printf("Enter course ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);
    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    do
    {
        printf("\n--- Update Course ---\n");
        printf("1. Name\n2. Duration (months)\n3. Fees\n");
        printf("4. Teacher ID\n0. Done\nChoice: ");
        scanf("%d", &choice);
        clearInput();

        if (choice == 1)
        {
            printf("Enter new course name: ");
            readLine(value, sizeof(value));
            escapeCourseText(escaped, value, sizeof(escaped));

            snprintf(query, sizeof(query),
                     "UPDATE course SET name='%s' WHERE id=%d", escaped, id);

            if (mysql_query(conn, query) == 0)
            {
                snprintf(courses[index].name, sizeof(courses[index].name), "%s", value);
                printf("Course name updated.\n");
            }
            else
                printf("MySQL error: %s\n", mysql_error(conn));
        }
        else if (choice >= 2 && choice <= 4)
        {
            printf("Enter new value: ");
            scanf("%d", &number);
            clearInput();

            if (choice == 4 && findEmployeeIndex(number) == -1)
            {
                printf("Teacher with this employee ID does not exist.\n");
                continue;
            }

            const char *column = choice == 2 ? "duration_months" : choice == 3 ? "fees"
                                                                               : "teacher_id";

            snprintf(query, sizeof(query),
                     "UPDATE course SET %s=%d WHERE id=%d", column, number, id);

            if (mysql_query(conn, query) == 0)
            {
                if (choice == 2)
                    courses[index].duration_months = number;
                if (choice == 3)
                    courses[index].fees = number;
                if (choice == 4)
                    courses[index].teacher_id = number;
                printf("Course updated successfully.\n");
            }
            else
                printf("MySQL error: %s\n", mysql_error(conn));
        }
        else if (choice != 0)
            printf("Invalid choice.\n");

    } while (choice != 0);
}

void deleteCourse()
{
    int id, index;
    char query[150];

    printf("Enter course ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);
    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM course WHERE id=%d", id);

    if (mysql_query(conn, query) == 0)
    {
        for (int i = index; i < courseCount - 1; i++)
            courses[i] = courses[i + 1];
        courseCount--;
        printf("Course deleted successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void courseMenu()
{
    int choice;

    do
    {
        printf("\n===== COURSE SERVICES =====\n");
        printf("1. Add Course\n2. View All Courses\n3. Search Course\n");
        printf("4. Update Course\n5. Delete Course\n0. Back\nChoice: ");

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
            addCourse();
            break;
        case 2:
            viewCourses();
            break;
        case 3:
            searchCourse();
            break;
        case 4:
            updateCourse();
            break;
        case 5:
            deleteCourse();
            break;
        case 0:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
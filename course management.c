/* Course service: included after employee.c; do not add another main(). */

struct Course {
    int id;
    char name[51];
    char duration[30];
    int fees;
    int teacher_id;
};

struct Course courses[MAX_RECORDS];
int courseCount = 0;

int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id)
            return i;
    }
    return -1;
}

int teacherExists(int id)
{
    return findEmployeeIndex(id) != -1;
}

void loadCourses(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    courseCount = 0;

    if (!runQuery("SELECT id, name, duration_months, fees, teacher_id FROM course ORDER BY id"))
        return;

    result = mysql_store_result(conn);

    if (result == NULL) {
        printf("Could not read courses: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && courseCount < MAX_RECORDS) {
        struct Course *c = &courses[courseCount];

        c->id = atoi(row[0] ? row[0] : "0");
        snprintf(c->name, sizeof(c->name), "%s", row[1] ? row[1] : "");
        snprintf(c->duration, sizeof(c->duration), "%s", row[2] ? row[2] : "");
        c->fees = row[3] ? atoi(row[3]) : 0;
        c->teacher_id = row[4] ? atoi(row[4]) : 0;

        courseCount++;
    }

    mysql_free_result(result);
}

void addCourse(void)
{
    struct Course c;
    char nameEsc[2 * sizeof(c.name) + 1];
    char durationEsc[2 * sizeof(c.duration) + 1];
    char query[600];

    printf("Enter Course ID: ");
    c.id = readNumber();

    if (c.id <= 0 || findCourseIndex(c.id) != -1) {
        printf("Invalid or already-existing Course ID.\n");
        return;
    }

    printf("Enter Course Name: ");
    readLine(c.name, sizeof(c.name));

    printf("Enter Course Duration: ");
    readLine(c.duration, sizeof(c.duration));

    printf("Enter Course Fees: ");
    c.fees = readNumber();

    printf("Enter Teacher ID: ");
    c.teacher_id = readNumber();

    if (c.name[0] == '\0' || c.duration[0] == '\0' || c.fees < 0) {
        printf("Course name and duration are required; fees cannot be negative.\n");
        return;
    }

    if (!teacherExists(c.teacher_id)) {
        printf("Teacher ID does not exist. Add the employee/teacher first.\n");
        return;
    }

    escapeSQL(nameEsc, c.name, sizeof(nameEsc));
    escapeSQL(durationEsc, c.duration, sizeof(durationEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO course (id,name,duration_months,fees,teacher_id) "
        "VALUES (%d,'%s','%s',%d,%d)",
        c.id, nameEsc, durationEsc, c.fees, c.teacher_id);

    if (runQuery(query)) {
        loadCourses();
        printf("Course added successfully.\n");
    }
}

void viewCourses(void)
{
    if (courseCount == 0) {
        printf("No course records found.\n");
        return;
    }

    printf("\n%-8s %-25s %-15s %-10s %-12s\n",
           "ID", "NAME", "DURATION", "FEES", "TEACHER ID");

    for (int i = 0; i < courseCount; i++) {
        printf("%-8d %-25.25s %-15.15s %-10d %-12d\n",
            courses[i].id,
            courses[i].name,
            courses[i].duration,
            courses[i].fees,
            courses[i].teacher_id);
    }
}

void searchCourse(void)
{
    int id, index;

    printf("Enter Course ID to search: ");
    id = readNumber();

    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    printf("\nCourse ID       : %d\n", courses[index].id);
    printf("Course Name     : %s\n", courses[index].name);
    printf("Duration        : %s\n", courses[index].duration);
    printf("Fees            : %d\n", courses[index].fees);
    printf("Teacher ID      : %d\n", courses[index].teacher_id);
}

void updateCourse(void)
{
    int id, index, choice, value;
    char input[51];
    char escaped[2 * sizeof(input) + 1];
    char query[600];

    printf("Enter Course ID to update: ");
    id = readNumber();

    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE COURSE ======\n");
        printf("1. Course Name\n");
        printf("2. Duration\n");
        printf("3. Fees\n");
        printf("4. Teacher ID\n");
        printf("0. Done\n");

        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {

            case 1:
                printf("Enter new course name: ");
                readLine(input, sizeof(input));

                if (input[0] == '\0') {
                    printf("Course name cannot be empty.\n");
                    continue;
                }

                escapeSQL(escaped, input, sizeof(escaped));

                snprintf(query, sizeof(query),
                    "UPDATE course SET name='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 2:
                printf("Enter new course duration: ");
                readLine(input, sizeof(input));

                if (input[0] == '\0') {
                    printf("Duration cannot be empty.\n");
                    continue;
                }

                escapeSQL(escaped, input, sizeof(escaped));

                snprintf(query, sizeof(query),
                    "UPDATE course SET duration_months='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 3:
                printf("Enter new fees: ");
                value = readNumber();

                if (value < 0) {
                    printf("Fees cannot be negative.\n");
                    continue;
                }

                snprintf(query, sizeof(query),
                    "UPDATE course SET fees=%d WHERE id=%d",
                    value, id);
                break;

            case 4:
                printf("Enter new Teacher ID: ");
                value = readNumber();

                if (!teacherExists(value)) {
                    printf("Teacher ID does not exist.\n");
                    continue;
                }

                snprintf(query, sizeof(query),
                    "UPDATE course SET teacher_id=%d WHERE id=%d",
                    value, id);
                break;

            case 0:
                continue;

            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadCourses();
            printf("Course field updated successfully.\n");
        }

    } while (choice != 0);
}

void deleteCourse(void)
{
    int id, index;
    char query[200];

    printf("Enter Course ID to delete: ");
    id = readNumber();

    index = findCourseIndex(id);

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
        "DELETE FROM course WHERE id=%d", id);

    if (runQuery(query)) {
        loadCourses();
        printf("Course deleted successfully.\n");
    }
    else {
        printf("Deletion may be blocked because students are enrolled in this course.\n");
    }
}

void courseMenu(void)
{
    int choice;

    do {
        printf("\n===== COURSE SERVICES =====\n");
        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Back to Administration\n");

        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1: addCourse(); break;
            case 2: viewCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

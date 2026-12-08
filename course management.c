#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ==========================================
// COURSE STRUCTURE
// ==========================================

struct Course
{
    int id;
    char name[51];
    int duration_months;
    int fees;
    int teacher_id;
};

// Array to store courses
struct Course courses[100];
int courseCount = 0;


// ==========================================
// FIND COURSE INDEX
// ==========================================

int findCourseIndex(int id)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].id == id)
        {
            return i;
        }
    }

    return -1;
}


// ==========================================
// ESCAPE COURSE TEXT
// ==========================================

void escapeCourseText(char input[], char output[])
{
    mysql_real_escape_string(
        conn,
        output,
        input,
        strlen(input)
    );
}


// ==========================================
// LOAD COURSES FROM MYSQL
// ==========================================

void loadCourses()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    courseCount = 0;

    if (mysql_query(conn, "SELECT * FROM course") != 0)
    {
        printf("Error loading courses: %s\n",
               mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error retrieving courses: %s\n",
               mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        if (courseCount >= 100)
        {
            printf("Course array is full!\n");
            break;
        }

        courses[courseCount].id = atoi(row[0]);

        snprintf(courses[courseCount].name,
                 sizeof(courses[courseCount].name),
                 "%s", row[1]);

        courses[courseCount].duration_months = atoi(row[2]);
        courses[courseCount].fees = atoi(row[3]);

        if (row[4] != NULL)
        {
            courses[courseCount].teacher_id = atoi(row[4]);
        }
        else
        {
            courses[courseCount].teacher_id = 0;
        }

        courseCount++;
    }

    mysql_free_result(result);

    printf("%d courses loaded successfully!\n", courseCount);
}


// ==========================================
// ADD COURSE
// ==========================================

void addCourse()
{
    struct Course c;

    char safeName[101];
    char query[500];

    if (courseCount >= 100)
    {
        printf("\nCourse array is full!\n");
        return;
    }

    printf("\nEnter Course ID: ");
    scanf("%d", &c.id);
    clearInput();

    // Check duplicate course ID
    if (findCourseIndex(c.id) != -1)
    {
        printf("\nCourse ID already exists!\n");
        return;
    }

    printf("Enter Course Name: ");
    readLine(c.name, sizeof(c.name));

    printf("Enter Duration (months): ");
    scanf("%d", &c.duration_months);
    clearInput();

    printf("Enter Course Fees: ");
    scanf("%d", &c.fees);
    clearInput();

    printf("Enter Teacher ID: ");
    scanf("%d", &c.teacher_id);
    clearInput();

    // Check whether teacher exists
    if (findEmployeeIndex(c.teacher_id) == -1)
    {
        printf("\nTeacher ID does not exist!\n");
        return;
    }

    escapeCourseText(c.name, safeName);

    snprintf(query, sizeof(query),
             "INSERT INTO course "
             "(id, name, duration_months, fees, teacher_id) "
             "VALUES (%d, '%s', %d, %d, %d)",
             c.id, safeName, c.duration_months,
             c.fees, c.teacher_id);

    // Insert into database first
    if (mysql_query(conn, query) == 0)
    {
        courses[courseCount] = c;
        courseCount++;

        printf("\nCourse added successfully!\n");
    }
    else
    {
        printf("\nError adding course: %s\n",
               mysql_error(conn));
    }
}


// ==========================================
// DISPLAY ONE COURSE
// ==========================================

void displayCourse(struct Course c)
{
    printf("\n------------------------------");
    printf("\nCourse ID       : %d", c.id);
    printf("\nCourse Name     : %s", c.name);
    printf("\nDuration        : %d months", c.duration_months);
    printf("\nFees            : %d", c.fees);
    printf("\nTeacher ID      : %d", c.teacher_id);
    printf("\n------------------------------\n");
}


// ==========================================
// VIEW ALL COURSES
// ==========================================

void viewCourses()
{
    if (courseCount == 0)
    {
        printf("\nNo courses found!\n");
        return;
    }

    printf("\n===== ALL COURSES =====\n");

    for (int i = 0; i < courseCount; i++)
    {
        displayCourse(courses[i]);
    }
}


// ==========================================
// SEARCH COURSE
// ==========================================

void searchCourse()
{
    int id;
    int index;

    printf("\nEnter Course ID to search: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);

    if (index == -1)
    {
        printf("\nCourse not found!\n");
    }
    else
    {
        printf("\nCourse found!\n");
        displayCourse(courses[index]);
    }
}


// ==========================================
// UPDATE COURSE
// ==========================================

void updateCourse()
{
    int id;
    int index;

    struct Course c;

    char safeName[101];
    char query[500];

    printf("\nEnter Course ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);

    if (index == -1)
    {
        printf("\nCourse not found!\n");
        return;
    }

    printf("\n===== CURRENT COURSE DETAILS =====\n");
    displayCourse(courses[index]);

    printf("\n===== ENTER NEW COURSE DETAILS =====\n");

    c.id = id;

    printf("Enter New Course Name: ");
    readLine(c.name, sizeof(c.name));

    printf("Enter New Duration (months): ");
    scanf("%d", &c.duration_months);
    clearInput();

    printf("Enter New Course Fees: ");
    scanf("%d", &c.fees);
    clearInput();

    printf("Enter New Teacher ID: ");
    scanf("%d", &c.teacher_id);
    clearInput();

    // Check whether new teacher exists
    if (findEmployeeIndex(c.teacher_id) == -1)
    {
        printf("\nTeacher ID does not exist!\n");
        return;
    }

    escapeCourseText(c.name, safeName);

    snprintf(query, sizeof(query),
             "UPDATE course SET "
             "name='%s', duration_months=%d, "
             "fees=%d, teacher_id=%d "
             "WHERE id=%d",
             safeName, c.duration_months,
             c.fees, c.teacher_id, id);

    // Update database first
    if (mysql_query(conn, query) == 0)
    {
        courses[index] = c;

        printf("\nCourse updated successfully!\n");

        displayCourse(courses[index]);
    }
    else
    {
        printf("\nError updating course: %s\n",
               mysql_error(conn));
    }
}


// ==========================================
// DELETE COURSE
// ==========================================

void deleteCourse()
{
    int id;
    int index;

    char query[200];

    printf("\nEnter Course ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findCourseIndex(id);

    if (index == -1)
    {
        printf("\nCourse not found!\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM course WHERE id=%d", id);

    // Delete from database first
    if (mysql_query(conn, query) == 0)
    {
        // Shift remaining courses to the left
        for (int i = index; i < courseCount - 1; i++)
        {
            courses[i] = courses[i + 1];
        }

        courseCount--;

        printf("\nCourse deleted successfully!\n");
    }
    else
    {
        printf("\nError deleting course: %s\n",
               mysql_error(conn));
    }
}


// ==========================================
// COURSE MENU
// ==========================================

void courseMenu()
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("       COURSE MANAGEMENT\n");
        printf("================================\n");

        printf("\n1. Add Course");
        printf("\n2. View All Courses");
        printf("\n3. Search Course");
        printf("\n4. Update Course");
        printf("\n5. Delete Course");
        printf("\n6. Back");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");
            clearInput();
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

            case 6:
                printf("\nReturning to Administration Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);
}
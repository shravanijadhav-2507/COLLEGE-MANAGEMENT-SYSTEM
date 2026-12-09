#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>


MYSQL *conn;

void connectDB()
{

    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        exit(1);
    }

    if (mysql_real_connect(
            conn,
            "127.0.0.1",
            "collegeuser",
            "college123",
            "college",
            3306,
            NULL,
            0) == NULL)
    {

        printf("Database connection failed!\n");
        printf("Error: %s\n", mysql_error(conn));

        mysql_close(conn);
        exit(1);
    }

    printf("\n====================================\n");
    printf(" Connected to MySQL successfully!\n");
    printf("====================================\n");
}


void clearInput()
{

    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        
    }
}


void readLine(char str[], int size)
{

    if (fgets(str, size, stdin) != NULL)
    {

        size_t len = strlen(str);

        if (len > 0 && str[len - 1] == '\n')
        {
            str[len - 1] = '\0';
        }
        else
        {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                // Clear extra characters
            }
        }
    }
    else
    {
        str[0] = '\0';
    }
}


#include "employee.c"
#include "course management.c"
#include "student.c"

int main()
{

    int choice;

   
    connectDB();

   
    loadEmployees();
    loadCourses();
    loadStudents();

    printf("\nAll records loaded successfully!\n");

    
    do
    {

        printf("\n");
        printf("====================================\n");
        printf("       COLLEGE MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Employee Services\n");
        printf("2. Course Services\n");
        printf("3. Student Services\n");
        printf("0. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {

            clearInput();

            printf("Invalid input! Enter a number.\n");

            continue;
        }

        clearInput();

        switch (choice)
        {

        case 1:
            employeeMenu();
            break;

        case 2:
            courseMenu();
            break;

        case 3:
            studentMenu();
            break;

        case 0:
            printf("\nThank you for using College Management System!\n");
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    
    mysql_close(conn);

    printf("\nDatabase connection closed.\n");

    return 0;
}
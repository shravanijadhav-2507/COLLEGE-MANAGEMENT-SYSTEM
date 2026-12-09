#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define MAX_RECORDS 100

MYSQL *conn;


void clearInput(void)
{
    int ch;
    while ((ch=getchar())!='\n' && ch!=EOF) { }
}

void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL) {
        str[0]='\0';
        return;
    }

    size_t len=strlen(str);
    if (len>0&& str[len-1]=='\n') {
        str[len - 1] = '\0';
    } else {
        clearInput();
    }
}

int readNumber(void)
{
    int value;
    int result;

    while ((result=scanf("%d", &value))!= 1){
        if (result==EOF) {
            printf("\nInput ended.\n");
            exit(0);
        }
        clearInput();
        printf("Enter a valid number: ");
    }

    clearInput();
    return value;
}


void escapeSQL(char destination[],const char source[],unsigned long destinationSize)
{
    unsigned long needed=2*(unsigned long)strlen(source) + 1;
    if (destinationSize < needed) {
        destination[0]='\0';
        return;
    }
    mysql_real_escape_string(conn,destination, source,(unsigned long)strlen(source));
}

int runQuery(const char query[])
{
    if (mysql_query(conn, query) != 0) {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

void connect_to_database(void)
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


#include "Employee.c"
#include "course management.c"
#include "Student.c"

int main(void)
{
    int choice;

    connect_to_database();

    
    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n====================================\n");
        printf("       COLLEGE MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("          ADMINISTRATION\n\n");
        printf("1. Employee Services\n");
        printf("2. Course Services\n");
        printf("3. Student Services\n");
        printf("0. Exit\n");
        printf("\nEnter your choice: ");

        choice = readNumber();

        switch (choice) {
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
                printf("Closing application...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    mysql_close(conn);
    printf("Database connection closed. Goodbye!\n");
    return 0;
}

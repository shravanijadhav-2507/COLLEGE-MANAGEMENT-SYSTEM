
struct Employee
{
    int id;
    char name[51];
    int dept_id;
    char address[101];
    char post[31];
    int age;
    int salary;
    char phone[11];
};

struct Employee employees[100];
int employeeCount = 0;


int findEmployeeIndex(int id)
{
    for (int i = 0; i < employeeCount; i++)
    {
        if (employees[i].id == id)
        {
            return i;
        }
    }
    return -1;
}


void escapeEmployeeText(char input[], char output[])
{
    mysql_real_escape_string(conn, output, input,
                             (unsigned long)strlen(input));
}

void loadEmployees()
{
    employeeCount = 0;

    if (mysql_query(conn, "SELECT id, name, dept_id, address, post, age, salary, phone FROM employee") != 0)
    {
        printf("Error loading employees: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL &&
           employeeCount < 100)
    {

        employees[employeeCount].id = atoi(row[0]);
        snprintf(employees[employeeCount].name, 51, "%s", row[1] ? row[1] : "");
        employees[employeeCount].dept_id = row[2] ? atoi(row[2]) : 0;
        snprintf(employees[employeeCount].address, 101, "%s", row[3] ? row[3] : "");
        snprintf(employees[employeeCount].post, 31, "%s", row[4] ? row[4] : "");
        employees[employeeCount].age = row[5] ? atoi(row[5]) : 0;
        employees[employeeCount].salary = row[6] ? atoi(row[6]) : 0;
        snprintf(employees[employeeCount].phone, 11, "%s", row[7] ? row[7] : "");

        employeeCount++;
    }

    mysql_free_result(result);
    printf("%d employee records loaded.\n", employeeCount);
}

void addEmployee()
{
    struct Employee e;
    char safeName[101], safeAddress[201], safePost[61], safePhone[21];
    char query[700];

    if (employeeCount >= 100)
    {
        printf("Employee array is full.\n");
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);
    clearInput();

    if (findEmployeeIndex(e.id) != -1)
    {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Enter Name: ");
    readLine(e.name, sizeof(e.name));

    printf("Enter Department ID: ");
    scanf("%d", &e.dept_id);
    clearInput();

    printf("Enter Address: ");
    readLine(e.address, sizeof(e.address));

    printf("Enter Post: ");
    readLine(e.post, sizeof(e.post));

    printf("Enter Age: ");
    scanf("%d", &e.age);
    clearInput();

    printf("Enter Salary: ");
    scanf("%d", &e.salary);
    clearInput();

    printf("Enter Phone: ");
    readLine(e.phone, sizeof(e.phone));

    escapeEmployeeText(e.name, safeName);
    escapeEmployeeText(e.address, safeAddress);
    escapeEmployeeText(e.post, safePost);
    escapeEmployeeText(e.phone, safePhone);

    snprintf(query, sizeof(query),
             "INSERT INTO employee "
             "(id, name, dept_id, address, post, age, salary, phone) "
             "VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
             e.id, safeName, e.dept_id, safeAddress,
             safePost, e.age, e.salary, safePhone);

    if (mysql_query(conn, query) == 0)
    {
        employees[employeeCount] = e;
        employeeCount++;
        printf("Employee added successfully.\n");
    }
    else
    {
        printf("Error adding employee: %s\n", mysql_error(conn));
    }
}


void displayEmployee(struct Employee e)
{
    printf("\nEmployee ID : %d\n", e.id);
    printf("Name        : %s\n", e.name);
    printf("Department  : %d\n", e.dept_id);
    printf("Address     : %s\n", e.address);
    printf("Post        : %s\n", e.post);
    printf("Age         : %d\n", e.age);
    printf("Salary      : %d\n", e.salary);
    printf("Phone       : %s\n", e.phone);
}

void viewEmployees()
{
    if (employeeCount == 0)
    {
        printf("No employee records found.\n");
        return;
    }

    printf("\n========== EMPLOYEE LIST ==========\n");

    for (int i = 0; i < employeeCount; i++)
    {
        displayEmployee(employees[i]);
        printf("-----------------------------------\n");
    }
}


void searchEmployee()
{
    int id;

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);
    clearInput();

    int index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found.\n");
    }
    else
    {
        displayEmployee(employees[index]);
    }
}

void updateEmployee()
{
    int id, index;
    struct Employee e;

    char safeName[101];
    char safeAddress[201];
    char safePost[61];
    char safePhone[21];

    char query[700];

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("\nEmployee not found!\n");
        return;
    }

    printf("\n===== CURRENT EMPLOYEE DETAILS =====\n");
    displayEmployee(employees[index]);

    printf("\n===== ENTER NEW EMPLOYEE DETAILS =====\n");

    e.id = id;

    printf("Enter New Name: ");
    readLine(e.name, sizeof(e.name));

    printf("Enter New Department ID: ");
    scanf("%d", &e.dept_id);
    clearInput();

    printf("Enter New Address: ");
    readLine(e.address, sizeof(e.address));

    printf("Enter New Post: ");
    readLine(e.post, sizeof(e.post));

    printf("Enter New Age: ");
    scanf("%d", &e.age);
    clearInput();

    printf("Enter New Salary: ");
    scanf("%d", &e.salary);
    clearInput();

    printf("Enter New Phone: ");
    readLine(e.phone, sizeof(e.phone));

   
    escapeEmployeeText(e.name, safeName);
    escapeEmployeeText(e.address, safeAddress);
    escapeEmployeeText(e.post, safePost);
    escapeEmployeeText(e.phone, safePhone);

   
    snprintf(query, sizeof(query),
             "UPDATE employee SET "
             "name='%s', dept_id=%d, address='%s', "
             "post='%s', age=%d, salary=%d, phone='%s' "
             "WHERE id=%d",
             safeName, e.dept_id, safeAddress,
             safePost, e.age, e.salary, safePhone, id);

    if (mysql_query(conn, query) == 0)
    {

      
        employees[index] = e;

        printf("\nEmployee updated successfully!\n");

        printf("\n===== UPDATED EMPLOYEE DETAILS =====\n");
        displayEmployee(employees[index]);
    }
    else
    {
        printf("\nError updating employee: %s\n",
               mysql_error(conn));
    }
}
void deleteEmployee()
{
    int id, index;
    char query[150];

    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findEmployeeIndex(id);

    if (index == -1)
    {
        printf("Employee not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM employee WHERE id=%d", id);

    if (mysql_query(conn, query) == 0)
    {

     
        for (int i = index; i < employeeCount - 1; i++)
        {
            employees[i] = employees[i + 1];
        }

        employeeCount--;
        printf("Employee deleted successfully.\n");
    }
    else
    {
        printf("Error deleting employee: %s\n", mysql_error(conn));
        printf("This employee may be assigned to a course.\n");
    }
}

void employeeMenu()
{
    int choice;

    do
    {
        printf("\n========== EMPLOYEE SERVICES ==========\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
        case 1:
            addEmployee();
            break;

        case 2:
            viewEmployees();
            break;

        case 3:
            searchEmployee();
            break;

        case 4:
            updateEmployee();
            break;

        case 5:
            deleteEmployee();
            break;

        case 0:
            printf("Returning to Administration menu...\n");
            break;

        default:
            printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);
}
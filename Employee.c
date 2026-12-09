struct Employee
{
    int id, dept_id, age, salary;
    char name[51], address[101], post[31], phone[11];
};

struct Employee employees[100];
int employeeCount = 0;

int findEmployeeIndex(int id)
{
    for (int i = 0; i < employeeCount; i++)
        if (employees[i].id == id)
            return i;
    return -1;
}

void escapeEmployeeText(char *out, const char *in, int size)
{
    mysql_real_escape_string(conn, out, in, (unsigned long)strlen(in));
}

void loadEmployees()
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT id,name,dept_id,address,post,age,salary,phone FROM employee"))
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

    employeeCount = 0;
    while ((row = mysql_fetch_row(res)) != NULL && employeeCount < 100)
    {
        struct Employee *e = &employees[employeeCount++];
        e->id = atoi(row[0]);
        snprintf(e->name, sizeof(e->name), "%s", row[1] ? row[1] : "");
        e->dept_id = row[2] ? atoi(row[2]) : 0;
        snprintf(e->address, sizeof(e->address), "%s", row[3] ? row[3] : "");
        snprintf(e->post, sizeof(e->post), "%s", row[4] ? row[4] : "");
        e->age = row[5] ? atoi(row[5]) : 0;
        e->salary = row[6] ? atoi(row[6]) : 0;
        snprintf(e->phone, sizeof(e->phone), "%s", row[7] ? row[7] : "");
    }
    mysql_free_result(res);
}

void displayEmployee(struct Employee e)
{
    printf("\nID: %d\nName: %s\nDepartment ID: %d\nAddress: %s\nPost: %s\nAge: %d\nSalary: %d\nPhone: %s\n",
           e.id, e.name, e.dept_id, e.address, e.post, e.age, e.salary, e.phone);
}

void addEmployee()
{
    struct Employee e;
    char name[101], address[201], post[61], phone[21];
    char query[1000];

    printf("Employee ID: ");
    scanf("%d", &e.id);
    clearInput();
    if (findEmployeeIndex(e.id) != -1)
    {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Name: ");
    readLine(e.name, sizeof(e.name));
    printf("Department ID: ");
    scanf("%d", &e.dept_id);
    clearInput();
    printf("Address: ");
    readLine(e.address, sizeof(e.address));
    printf("Post: ");
    readLine(e.post, sizeof(e.post));
    printf("Age: ");
    scanf("%d", &e.age);
    clearInput();
    printf("Salary: ");
    scanf("%d", &e.salary);
    clearInput();
    printf("Phone: ");
    readLine(e.phone, sizeof(e.phone));

    escapeEmployeeText(name, e.name, sizeof(name));
    escapeEmployeeText(address, e.address, sizeof(address));
    escapeEmployeeText(post, e.post, sizeof(post));
    escapeEmployeeText(phone, e.phone, sizeof(phone));

    snprintf(query, sizeof(query),
             "INSERT INTO employee(id,name,dept_id,address,post,age,salary,phone) "
             "VALUES(%d,'%s',%d,'%s','%s',%d,%d,'%s')",
             e.id, name, e.dept_id, address, post, e.age, e.salary, phone);

    if (mysql_query(conn, query) == 0)
    {
        if (employeeCount < 100)
            employees[employeeCount++] = e;
        printf("Employee added successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void viewEmployees()
{
    if (employeeCount == 0)
    {
        printf("No employees found.\n");
        return;
    }
    for (int i = 0; i < employeeCount; i++)
    {
        printf("\n---------------- Employee %d ----------------\n", i + 1);
        displayEmployee(employees[i]);
    }
}

void searchEmployee()
{
    int id, index;
    printf("Enter employee ID: ");
    scanf("%d", &id);
    clearInput();

    index = findEmployeeIndex(id);
    if (index == -1)
        printf("Employee not found.\n");
    else
        displayEmployee(employees[index]);
}

void updateEmployee()
{
    int id, index, choice;
    char value[201], escaped[402], query[700];

    printf("Enter employee ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findEmployeeIndex(id);
    if (index == -1)
    {
        printf("Employee not found.\n");
        return;
    }

    do
    {
        printf("\n--- Update Employee ---\n");
        printf("1. Name\n2. Department ID\n3. Address\n4. Post\n");
        printf("5. Age\n6. Salary\n7. Phone\n0. Done\nChoice: ");
        scanf("%d", &choice);
        clearInput();

        if (choice == 1 || choice == 3 || choice == 4 || choice == 7)
        {
            printf("Enter new value: ");
            readLine(value, sizeof(value));
            escapeEmployeeText(escaped, value, sizeof(escaped));

            const char *column = choice == 1 ? "name" : choice == 3 ? "address"
                                                    : choice == 4   ? "post"
                                                                    : "phone";

            snprintf(query, sizeof(query),
                     "UPDATE employee SET %s='%s' WHERE id=%d", column, escaped, id);

            if (mysql_query(conn, query) == 0)
            {
                if (choice == 1)
                    snprintf(employees[index].name, sizeof(employees[index].name), "%s", value);
                if (choice == 3)
                    snprintf(employees[index].address, sizeof(employees[index].address), "%s", value);
                if (choice == 4)
                    snprintf(employees[index].post, sizeof(employees[index].post), "%s", value);
                if (choice == 7)
                    snprintf(employees[index].phone, sizeof(employees[index].phone), "%s", value);
                printf("Updated successfully.\n");
            }
            else
                printf("MySQL error: %s\n", mysql_error(conn));
        }
        else if (choice >= 2 && choice <= 6)
        {
            int number;
            printf("Enter new number: ");
            scanf("%d", &number);
            clearInput();

            const char *column = choice == 2 ? "dept_id" : choice == 5 ? "age"
                                                                       : "salary";

            if (choice == 2 || choice == 5 || choice == 6)
            {
                snprintf(query, sizeof(query),
                         "UPDATE employee SET %s=%d WHERE id=%d", column, number, id);

                if (mysql_query(conn, query) == 0)
                {
                    if (choice == 2)
                        employees[index].dept_id = number;
                    if (choice == 5)
                        employees[index].age = number;
                    if (choice == 6)
                        employees[index].salary = number;
                    printf("Updated successfully.\n");
                }
                else
                    printf("MySQL error: %s\n", mysql_error(conn));
            }
        }
        else if (choice != 0)
            printf("Invalid choice.\n");

    } while (choice != 0);
}

void deleteEmployee()
{
    int id, index;
    char query[150];

    printf("Enter employee ID to delete: ");
    scanf("%d", &id);
    clearInput();

    index = findEmployeeIndex(id);
    if (index == -1)
    {
        printf("Employee not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM employee WHERE id=%d", id);
    if (mysql_query(conn, query) == 0)
    {
        for (int i = index; i < employeeCount - 1; i++)
            employees[i] = employees[i + 1];
        employeeCount--;
        printf("Employee deleted successfully.\n");
    }
    else
        printf("MySQL error: %s\n", mysql_error(conn));
}

void employeeMenu()
{
    int choice;
    do
    {
        printf("\n===== EMPLOYEE SERVICES =====\n");
        printf("1. Add Employee\n2. View All Employees\n3. Search Employee\n");
        printf("4. Update Employee\n5. Delete Employee\n0. Back\nChoice: ");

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
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
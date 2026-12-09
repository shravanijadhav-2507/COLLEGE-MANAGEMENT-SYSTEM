/* Employee service: included by main.c; do not add another main(). */

struct Employee {
    int id;
    char name[51];
    int dept_id;
    char address[101];
    char post[31];
    int age;
    int salary;
    char phone[11];
};

struct Employee employees[MAX_RECORDS];
int employeeCount = 0;

int findEmployeeIndex(int id)
{
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id)
            return i;
    }
    return -1;
}

void loadEmployees(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    employeeCount = 0;

    if (!runQuery("SELECT id, name, dept_id, address, post, age, salary, phone FROM employee ORDER BY id"))
        return;

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Could not read employees: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && employeeCount < MAX_RECORDS) {
        struct Employee *e = &employees[employeeCount];

        e->id = atoi(row[0] ? row[0] : "0");
        snprintf(e->name, sizeof(e->name), "%s", row[1] ? row[1] : "");
        e->dept_id = row[2] ? atoi(row[2]) : 0;
        snprintf(e->address, sizeof(e->address), "%s", row[3] ? row[3] : "");
        snprintf(e->post, sizeof(e->post), "%s", row[4] ? row[4] : "");
        e->age = row[5] ? atoi(row[5]) : 0;
        e->salary = row[6] ? atoi(row[6]) : 0;
        snprintf(e->phone, sizeof(e->phone), "%s", row[7] ? row[7] : "");
        employeeCount++;
    }

    mysql_free_result(result);
}

void addEmployee(void)
{
    struct Employee e;
    char nameEsc[2 * sizeof(e.name) + 1];
    char addressEsc[2 * sizeof(e.address) + 1];
    char postEsc[2 * sizeof(e.post) + 1];
    char phoneEsc[2 * sizeof(e.phone) + 1];
    char query[1200];

    if (employeeCount >= MAX_RECORDS) {
        printf("Employee list is full (maximum %d in the display cache).\n", MAX_RECORDS);
        return;
    }

    printf("Enter Employee ID: ");
    e.id = readNumber();

    if (e.id <= 0 || findEmployeeIndex(e.id) != -1) {
        printf("Invalid or already-existing Employee ID.\n");
        return;
    }

    printf("Enter Name: ");
    readLine(e.name, sizeof(e.name));
    printf("Enter Department ID: ");
    e.dept_id = readNumber();
    printf("Enter Address: ");
    readLine(e.address, sizeof(e.address));
    printf("Enter Post: ");
    readLine(e.post, sizeof(e.post));
    printf("Enter Age: ");
    e.age = readNumber();
    printf("Enter Salary: ");
    e.salary = readNumber();
    printf("Enter Phone (maximum 10 characters): ");
    readLine(e.phone, sizeof(e.phone));

    if (e.name[0] == '\0' || e.age <= 0 || e.salary < 0) {
        printf("Name must not be empty; age must be positive and salary cannot be negative.\n");
        return;
    }

    escapeSQL(nameEsc, e.name, sizeof(nameEsc));
    escapeSQL(addressEsc, e.address, sizeof(addressEsc));
    escapeSQL(postEsc, e.post, sizeof(postEsc));
    escapeSQL(phoneEsc, e.phone, sizeof(phoneEsc));

    snprintf(query, sizeof(query),
        "INSERT INTO employee (id,name,dept_id,address,post,age,salary,phone) "
        "VALUES (%d,'%s',%d,'%s','%s',%d,%d,'%s')",
        e.id, nameEsc, e.dept_id, addressEsc, postEsc, e.age, e.salary, phoneEsc);

    if (runQuery(query)) {
        loadEmployees();
        printf("Employee added successfully.\n");
    }
}

void viewEmployees(void)
{
    if (employeeCount == 0) {
        printf("No employee records found.\n");
        return;
    }

    printf("\n%-6s %-20s %-8s %-18s %-15s %-6s %-10s %-12s\n",
           "ID", "NAME", "DEPT ID", "ADDRESS", "POST", "AGE", "SALARY", "PHONE");

    for (int i = 0; i < employeeCount; i++) {
        printf("%-6d %-20.20s %-8d %-18.18s %-15.15s %-6d %-10d %-12s\n",
            employees[i].id, employees[i].name, employees[i].dept_id,
            employees[i].address, employees[i].post, employees[i].age,
            employees[i].salary, employees[i].phone);
    }
}

void searchEmployee(void)
{
    int id, index;
    printf("Enter Employee ID to search: ");
    id = readNumber();
    index = findEmployeeIndex(id);

    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    printf("\nID       : %d\n", employees[index].id);
    printf("Name     : %s\n", employees[index].name);
    printf("Dept ID  : %d\n", employees[index].dept_id);
    printf("Address  : %s\n", employees[index].address);
    printf("Post     : %s\n", employees[index].post);
    printf("Age      : %d\n", employees[index].age);
    printf("Salary   : %d\n", employees[index].salary);
    printf("Phone    : %s\n", employees[index].phone);
}

void updateEmployee(void)
{
    int id, index, choice, value;
    char input[101], escaped[2 * sizeof(input) + 1], query[700];

    printf("Enter Employee ID to update: ");
    id = readNumber();
    index = findEmployeeIndex(id);

    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    do {
        printf("\n====== UPDATE EMPLOYEE ======\n");
        printf("1. Name\n2. Department ID\n3. Address\n4. Post\n");
        printf("5. Age\n6. Salary\n7. Phone\n0. Done\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE employee SET name='%s' WHERE id=%d", escaped, id);
                break;
            case 2:
                printf("Enter new Department ID: ");
                value = readNumber();
                snprintf(query, sizeof(query), "UPDATE employee SET dept_id=%d WHERE id=%d", value, id);
                break;
            case 3:
                printf("Enter new address: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE employee SET address='%s' WHERE id=%d", escaped, id);
                break;
            case 4:
                printf("Enter new post: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE employee SET post='%s' WHERE id=%d", escaped, id);
                break;
            case 5:
                printf("Enter new age: ");
                value = readNumber();
                if (value <= 0) { printf("Age must be positive.\n"); continue; }
                snprintf(query, sizeof(query), "UPDATE employee SET age=%d WHERE id=%d", value, id);
                break;
            case 6:
                printf("Enter new salary: ");
                value = readNumber();
                if (value < 0) { printf("Salary cannot be negative.\n"); continue; }
                snprintf(query, sizeof(query), "UPDATE employee SET salary=%d WHERE id=%d", value, id);
                break;
            case 7:
                printf("Enter new phone: ");
                readLine(input, sizeof(input));
                escapeSQL(escaped, input, sizeof(escaped));
                snprintf(query, sizeof(query), "UPDATE employee SET phone='%s' WHERE id=%d", escaped, id);
                break;
            case 0:
                continue;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        if (runQuery(query)) {
            loadEmployees();
            printf("Employee field updated successfully.\n");
        }
    } while (choice != 0);
}

void deleteEmployee(void)
{
    int id, index;
    char query[200];

    printf("Enter Employee ID to delete: ");
    id = readNumber();
    index = findEmployeeIndex(id);

    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM employee WHERE id=%d", id);

    if (runQuery(query)) {
        loadEmployees();
        printf("Employee deleted successfully.\n");
    } else {
        printf("Deletion may be blocked because this employee is assigned as a course teacher.\n");
    }
}

void employeeMenu(void)
{
    int choice;

    do {
        printf("\n===== EMPLOYEE SERVICES =====\n");
        printf("1. Add Employee\n2. View All Employees\n3. Search Employee by ID\n");
        printf("4. Update Employee\n5. Delete Employee\n0. Back to Administration\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

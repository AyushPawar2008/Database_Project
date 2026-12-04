#include <stdio.h>
#include <string.h>

#define MAX_EMP 100

struct Employee {
    char name[50], contact[15], address[100], post[50], email[50];
    int id, dept_id, age;
};

static void clearinput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}


static void readline(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }
    int i = 0;
    while (str[i] != '\0' && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        str[i] = '\0';
    else
        clearinput();   
}

int find_employee(struct Employee emp[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (emp[i].id == id)
            return i;
    return -1;
}

int create_employee(struct Employee emp[], int count, int n) {
    for (int k = 0; k < n; k++) {
        if (count >= MAX_EMP) {
            printf("Employee list is full.\n");
            break;
        }
        printf("\nEnter details for employee %d:\n", count + 1);

        printf("Name: ");
        readline(emp[count].name, sizeof(emp[count].name));
        printf("Contact: ");
        readline(emp[count].contact, sizeof(emp[count].contact));
        printf("Address: ");
        readline(emp[count].address, sizeof(emp[count].address));
        printf("Post: ");
        readline(emp[count].post, sizeof(emp[count].post));
        printf("Email: ");
        readline(emp[count].email, sizeof(emp[count].email));

        printf("ID: ");
        scanf("%d", &emp[count].id);
        clearinput();
        printf("Department ID: ");
        scanf("%d", &emp[count].dept_id);
        clearinput();
        printf("Age: ");
        scanf("%d", &emp[count].age);
        clearinput();

        count++;
    }
    return count;
}

void view_employee(struct Employee emp[], int n, int id) {
    int i = find_employee(emp, n, id);
    if (i == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }
    printf("Employee Details:\n");
    printf("Name: %s\n", emp[i].name);
    printf("Contact: %s\n", emp[i].contact);
    printf("Address: %s\n", emp[i].address);
    printf("Post: %s\n", emp[i].post);
    printf("Email: %s\n", emp[i].email);
    printf("ID: %d\n", emp[i].id);
    printf("Department ID: %d\n", emp[i].dept_id);
    printf("Age: %d\n", emp[i].age);
}

void view_all_employees(struct Employee emp[], int n) {
    if (n == 0) {
        printf("No employees to show.\n");
        return;
    }
    printf("All Employees:\n");
    for (int i = 0; i < n; i++) {
        printf("\nEmployee %d:\n", i + 1);
        printf("Name: %s\n", emp[i].name);
        printf("Contact: %s\n", emp[i].contact);
        printf("Address: %s\n", emp[i].address);
        printf("Post: %s\n", emp[i].post);
        printf("Email: %s\n", emp[i].email);
        printf("ID: %d\n", emp[i].id);
        printf("Department ID: %d\n", emp[i].dept_id);
        printf("Age: %d\n", emp[i].age);
    }
}

int delete_employee(struct Employee emp[], int n) {
    int choice, id, idx;

    do {
        printf("\n1.Delete an employee\n0.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearinput();

        switch (choice) {
            case 1:
                printf("Enter employee ID to delete: ");
                scanf("%d", &id);
                clearinput();
                idx = find_employee(emp, n, id);
                if (idx == -1) {
                    printf("Employee with ID %d not found.\n", id);
                } else {
                    for (int i = idx; i < n - 1; i++)
                        emp[i] = emp[i + 1];
                    n--;
                    printf("Employee with ID %d deleted successfully.\n", id);
                }
                break;
            case 0:
                printf("Exiting delete...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return n;
}

void update_employee(struct Employee emp[], int n) {
    int id, i, field_choice;

    printf("Enter employee ID to update: ");
    scanf("%d", &id);
    clearinput();

    i = find_employee(emp, n, id);
    if (i == -1) {
        printf("Employee with ID %d not found.\n", id);
        return;
    }

    do {
        printf("\nSelect which field to update for employee ID %d:\n", id);
        printf("1. Name\n2. Contact\n3. Address\n4. Post\n5. Email\n6. Department ID\n7. Age\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &field_choice);
        clearinput();

        switch (field_choice) {
            case 1:
                printf("Name: ");
                readline(emp[i].name, sizeof(emp[i].name));
                printf("Name updated successfully.\n");
                break;
            case 2:
                printf("Contact: ");
                readline(emp[i].contact, sizeof(emp[i].contact));
                printf("Contact updated successfully.\n");
                break;
            case 3:
                printf("Address: ");
                readline(emp[i].address, sizeof(emp[i].address));
                printf("Address updated successfully.\n");
                break;
            case 4:
                printf("Post: ");
                readline(emp[i].post, sizeof(emp[i].post));
                printf("Post updated successfully.\n");
                break;
            case 5:
                printf("Email: ");
                readline(emp[i].email, sizeof(emp[i].email));
                printf("Email updated successfully.\n");
                break;
            case 6:
                printf("Department ID: ");
                scanf("%d", &emp[i].dept_id);
                clearinput();
                printf("Department ID updated successfully.\n");
                break;
            case 7:
                printf("Age: ");
                scanf("%d", &emp[i].age);
                clearinput();
                printf("Age updated successfully.\n");
                break;
            case 0:
                printf("Exiting update...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (field_choice != 0);

    printf("\nUpdated employee:\n");
    view_employee(emp, n, id);
}

void employee_menu() {
    struct Employee emp[MAX_EMP];
    int count = 0, id, choice, n;

    do {
        printf("\n1.Create Employee\n2.View All Employees\n3.View Employee Details\n4.Delete Employee\n5.Update Employee\n0.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearinput();

        switch (choice) {
            case 1:
                printf("Enter number of employees to add: ");
                scanf("%d", &n);
                clearinput();
                count = create_employee(emp, count, n);
                break;
            case 2:
                view_all_employees(emp, count);
                break;
            case 3:
                printf("Enter employee ID to view details: ");
                scanf("%d", &id);
                clearinput();
                view_employee(emp, count, id);
                break;
            case 4:
                count = delete_employee(emp, count);
                break;
            case 5:
                update_employee(emp, count);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}
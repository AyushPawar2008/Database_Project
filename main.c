#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

MYSQL *conn;   // one connection, used by every service

void connectDB() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        exit(1);
    }
    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser", "college123",
                           "college", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
}

void clearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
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
        clearInput();
}

#include "employee.c"   // must come first
#include "course.c"     // uses employee functions
#include "student.c"    // uses course functions

int main() {
    int choice;

    connectDB();
    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Employee services\n2. Course services\n3. Student services\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: employeeMenu(); break;
            case 2: courseMenu();   break;
            case 3: studentMenu();  break;
            case 0: mysql_close(conn); printf("Bye\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}
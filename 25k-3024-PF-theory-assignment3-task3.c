#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    char designation[50];
    double salary;
} Employee;

void displayEmployees(Employee emp[], int n) {
	int i;
    printf("ID\tName\tDesignation\tSalary\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%s\t%s\t%.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
    }
}

void findHighestSalary(Employee emp[], int n) {
    double maxSalary = emp[0].salary;
    int idx = 0;
    int i;
    for (i = 1; i < n; i++) {
        if (emp[i].salary > maxSalary) {
            maxSalary = emp[i].salary;
            idx = i;
        }
    }
    printf("\nEmployee with highest salary:\n");
    printf("%d\t%s\t%s\t%.2lf\n", emp[idx].id, emp[idx].name, emp[idx].designation, emp[idx].salary);
}

void searchEmployee(Employee emp[], int n) {
    int choice;
    printf("Search by 1.ID or 2.Name: ");
    scanf("%d", &choice);
    if (choice == 1) {
        int searchId;
        printf("Enter ID: ");
        scanf("%d", &searchId);
        int i;
        for (i = 0; i < n; i++) {
            if (emp[i].id == searchId) {
                printf("Found: %d %s %s %.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("ID not found.\n");
    } else if (choice == 2) {
        char searchName[50];
        printf("Enter Name: ");
        scanf("%s", searchName);
        int i;
        for (i = 0; i < n; i++) {
            if (strcmp(emp[i].name, searchName) == 0) {
                printf("Found: %d %s %s %.2lf\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("Name not found.\n");
    }
}

int main() {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);
	int i;
    Employee emp[n];
    for (i = 0; i < n; i++) {
        printf("Enter ID, Name, Designation, Salary: ");
        scanf("%d %s %s %lf", &emp[i].id, emp[i].name, emp[i].designation, &emp[i].salary);
    }

    displayEmployees(emp, n);
    findHighestSalary(emp, n);
    searchEmployee(emp, n);
	
    // Example: give 10% bonus if salary < 50000
    for (i = 0; i < n; i++) {
        if (emp[i].salary < 50000) emp[i].salary *= 1.1;
    }
    printf("\nAfter bonus:\n");
    displayEmployees(emp, n);

    return 0;
}


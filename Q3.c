#include <stdio.h>
#include <string.h>
struct Employee
{
    int id;
    char name[50], designation[30];
    float salary;
};
void displayEmployees(struct Employee emp[], int n)
{
    printf("\n------ All Employee Records -------\n");
    for (int i = 0; i < n; i++)
        printf("ID:%d | Name:%s | Designation:%s | Salary=%.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
}
void findHighestSalary(struct Employee emp[], int n)
{
    int pos = 0;
    for (int i = 1; i < n; i++)
        if (emp[i].salary > emp[pos].salary)
            pos = i;
    printf("\n!!!! Highest Salary Alert !!!\nID:%d \nName:%s \nDesignation:%s \nSalary=%.2f\n", emp[pos].id, emp[pos].name, emp[pos].designation, emp[pos].salary);
}
void searchEmployee(struct Employee emp[], int n)
{
    int choice;
    printf("\nSearch Employee by 1-ID 2-name : ");
    scanf("%d", &choice);
    getchar();
    if (choice == 1)
    {
        int sid, found = 0;
        printf("Enter ID to search : ");
        scanf("%d", &sid);
        for (int i = 0; i < n; i++)
            if (emp[i].id == sid)
            {
                printf("Found -> ID:%d \nName:%s \nDesignation:%s \nSalary=%.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        if (!found)
            printf("No employee with ID %d found\n", sid);
    }
    else if (choice == 2)
    {
        char sname[50];
        int found = 0;
        printf("Enter name to search : ");
        fgets(sname, 50, stdin);
        sname[strcspn(sname, "\n")] = 0;
        for (int i = 0; i < n; i++)
            if (strcmp(emp[i].name, sname) == 0)
            {
                printf("Found= ID:%d \nName:%s \nDesignation:%s \nSalary=%.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        if (!found)
            printf("No employee named %s found\n", sname);
    }
    else
        printf("Invalid choice\n");
}
void giveBonus(struct Employee emp[], int n, float threshold)
{
    for (int i = 0; i < n; i++)
        if (emp[i].salary < threshold)
            emp[i].salary = emp[i].salary * 1.1;
    printf("\n10%% Bonus applied to employees with salary below %.2f\n", threshold);
}
int main()
{
    int n;
    printf("Number of employees you wanna enter= ");
    scanf("%d", &n);
    getchar();
    struct Employee emp[n];
    for (int i = 0; i < n; i++)
    {
        printf("\nEnter details of employee %d\n", i + 1);
        printf("ID=");
        scanf("%d", &emp[i].id);
        getchar();
        printf("Name=");
        fgets(emp[i].name, 50, stdin);
        emp[i].name[strcspn(emp[i].name, "\n")] = 0;
        printf("Designation=");
        fgets(emp[i].designation, 30, stdin);
        emp[i].designation[strcspn(emp[i].designation, "\n")] = 0;
        printf("Salary=");
        scanf("%f", &emp[i].salary);
        getchar();
    }
    displayEmployees(emp, n);
    findHighestSalary(emp, n);
    giveBonus(emp, n, 50000);
    searchEmployee(emp, n);
    giveBonus(emp, n, 50000);
    displayEmployees(emp, n);
    return 0;
}

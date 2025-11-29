#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int id;
    char name[100];
    char batch[32];
    char memtype[16];
    char regdate[16];
    char dob[16];
    char interest[16];
};

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

char *readLineStd()
{
    int cap = 128;
    int len = 0;
    char *b = (char *)malloc(cap);
    if (!b)
    {
        printf("Memory Error\n");
        exit(1);
    }

    int c;
    while (1)
    {
        c = getchar();
        if (c == EOF || c == '\n')
            break;

        if (len + 1 >= cap)
        {
            cap *= 2;
            char *t = (char *)realloc(b, cap);
            if (!t)
            {
                free(b);
                printf("Memory Error\n");
                exit(1);
            }
            b = t;
        }
        b[len++] = c;
    }
    b[len] = 0;
    return b;
}

struct Student *ensureCap(struct Student *a, int *cap, int need)
{
    if (need <= *cap)
        return a;

    int nc = *cap * 2;
    if (nc < need)
        nc = need;
    if (nc == 0)
        nc = 4;

    struct Student *t = (struct Student *)realloc(a, nc * sizeof(struct Student));
    if (!t)
    {
        printf("Memory Error\n");
        exit(1);
    }

    *cap = nc;
    return t;
}

int loadDatabase(const char *fname, struct Student **pa, int *pn, int *pcap)
{
    FILE *f = fopen(fname, "rb");
    if (!f)
        return 0;

    *pn = 0;
    struct Student s;
    while (fread(&s, sizeof(struct Student), 1, f) == 1)
    {
        *pa = ensureCap(*pa, pcap, *pn + 1);
        (*pa)[*pn] = s;
        (*pn)++;
    }
    fclose(f);
    return 1;
}

int saveDatabase(const char *fname, struct Student *a, int n)
{
    FILE *f = fopen(fname, "wb");
    if (!f)
        return 0;
    fwrite(a, sizeof(struct Student), n, f);
    fclose(f);
    return 1;
}

int addStudent(struct Student *s, const char *fname, struct Student **pa, int *pn, int *pcap)
{
    for (int i = 0; i < *pn; i++)
    {
        if ((*pa)[i].id == s->id)
            return 0;
    }

    *pa = ensureCap(*pa, pcap, *pn + 1);
    (*pa)[*pn] = *s;
    (*pn)++;

    return 1;
}

int findByID(struct Student *a, int n, int id)
{
    for (int i = 0; i < n; i++)
        if (a[i].id == id)
            return i;
    return -1;
}
int updateStudent(int id, struct Student *a, int n, const char *fname)
{
    int idx = findByID(a, n, id);
    if (idx < 0)
        return 0;

    printf("Enter new batch=");
    char *t = readLineStd();
    strncpy(a[idx].batch, t, sizeof(a[idx].batch) - 1);
    a[idx].batch[sizeof(a[idx].batch) - 1] = 0;
    free(t);

    printf("Enter new membership type (IEEE/ACM): ");
    t = readLineStd();
    strncpy(a[idx].memtype, t, sizeof(a[idx].memtype) - 1);
    a[idx].memtype[sizeof(a[idx].memtype) - 1] = 0;
    free(t);

    saveDatabase(fname, a, n);
    return 1;
}

int deleteStudent(int id, struct Student **pa, int *pn, const char *fname)
{
    int idx = findByID(*pa, *pn, id);
    if (idx < 0)
        return 0;

    for (int i = idx; i < (*pn) - 1; i++)
        (*pa)[i] = (*pa)[i + 1];

    (*pn)--;

    saveDatabase(fname, *pa, *pn);
    return 1;
}

void printAll(struct Student *a, int n)
{
    if (n == 0)
    {
        printf("The database is currently empty.\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        printf("ID=%d\nName=%s\nBatch=%s\nType=%s\nReg=%s\nDOB=%s\nInterest=%s\n\n",
               a[i].id, a[i].name, a[i].batch, a[i].memtype, a[i].regdate, a[i].dob, a[i].interest);
    }
}

void reportBatch(struct Student *a, int n)
{
    char b[32];
    char t[16];

    printf("Enter batch filter (CS/SE/CYS/AI): ");
    char *p = readLineStd();
    strncpy(b, p, sizeof(b) - 1);
    b[sizeof(b) - 1] = 0;
    free(p);

    printf("Enter membership filter (IEEE/ACM/Both): ");
    p = readLineStd();
    strncpy(t, p, sizeof(t) - 1);
    t[sizeof(t) - 1] = 0;
    free(p);

    int found = 0;
    for (int i = 0; i < n; i++)
    {
        int matchBatch = (strcmp(a[i].batch, b) == 0);
        int matchType = (strcmp(t, "Both") == 0) || (strcmp(a[i].memtype, t) == 0);

        if (matchBatch && matchType)
        {
            printf("ID=%d Name=%s Type=%s Interest=%s\n", a[i].id, a[i].name, a[i].memtype, a[i].interest);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No records found matching the criteria.\n");
    }
}

int main(void)
{
    const char *fname = "members.dat";
    int cap = 0;
    int n = 0;
    struct Student *a = NULL;

    printf("Loading database...\n");
    loadDatabase(fname, &a, &n, &cap);
    printf("%d records loaded.\n", n);

    while (1)
    {
        printf("\n--- Student Database Menu ---\n");
        printf("1 Register\n2 Update\n3 Delete\n4 View All\n5 Batch Report\n6 Exit\n");
        printf("Enter choice: ");

        int ch;
        if (scanf("%d", &ch) != 1)
        {
            clearInputBuffer();
            break;
        }
        clearInputBuffer();

        if (ch == 1)
        {
            struct Student s;

            printf("Enter ID: ");
            if (scanf("%d", &s.id) != 1)
            {
                clearInputBuffer();
                printf("Invalid ID entered. Registration failed.\n");
                continue;
            }
            clearInputBuffer();

            if (findByID(a, n, s.id) >= 0)
            {
                printf("Error: Duplicate ID found.\n");
                continue;
            }

            printf("Enter full name: ");
            char *p = readLineStd();
            strncpy(s.name, p, sizeof(s.name) - 1);
            s.name[sizeof(s.name) - 1] = 0;
            free(p);

            printf("Enter batch (e.g., CS, SE): ");
            p = readLineStd();
            strncpy(s.batch, p, sizeof(s.batch) - 1);
            s.batch[sizeof(s.batch) - 1] = 0;
            free(p);

            printf("Enter membership type (IEEE/ACM): ");
            p = readLineStd();
            strncpy(s.memtype, p, sizeof(s.memtype) - 1);
            s.memtype[sizeof(s.memtype) - 1] = 0;
            free(p);

            printf("Enter registration date (YYYY-MM-DD): ");
            p = readLineStd();
            strncpy(s.regdate, p, sizeof(s.regdate) - 1);
            s.regdate[sizeof(s.regdate) - 1] = 0;
            free(p);

            printf("Enter DOB (YYYY-MM-DD): ");
            p = readLineStd();
            strncpy(s.dob, p, sizeof(s.dob) - 1);
            s.dob[sizeof(s.dob) - 1] = 0;
            free(p);

            printf("Enter interest (IEEE/ACM/Both): ");
            p = readLineStd();
            strncpy(s.interest, p, sizeof(s.interest) - 1);
            s.interest[sizeof(s.interest) - 1] = 0;
            free(p);

            if (addStudent(&s, fname, &a, &n, &cap))
            {
                printf("Student registered successfully.\n");
            }
            else
            {
                printf("Student registration failed (Internal error).\n");
            }
        }
        else if (ch == 2)
        {
            int id;
            printf("Enter ID to update: ");
            if (scanf("%d", &id) != 1)
            {
                clearInputBuffer();
                printf("Invalid ID entered.\n");
                continue;
            }
            clearInputBuffer();
            if (updateStudent(id, a, n, fname))
            {
                printf("Student record updated successfully.\n");
            }
            else
            {
                printf("Error: Student ID %d not found.\n", id);
            }
        }
        else if (ch == 3)
        {
            int id;
            printf("Enter ID to delete: ");
            if (scanf("%d", &id) != 1)
            {
                clearInputBuffer();
                printf("Invalid ID entered.\n");
                continue;
            }
            clearInputBuffer();
            if (deleteStudent(id, &a, &n, fname))
            {
                printf("Student ID %d deleted successfully.\n", id);
            }
            else
            {
                printf("Error: Student ID %d not found.\n", id);
            }
        }
        else if (ch == 4)
        {
            printAll(a, n);
        }
        else if (ch == 5)
        {
            reportBatch(a, n);
        }
        else if (ch == 6)
        {
            printf("Saving database and exiting...\n");
            saveDatabase(fname, a, n);
            break;
        }
        else
        {
            printf("Invalid choice. Please enter a number between 1 and 6.\n");
        }
    }
    if (a)
    {
        free(a);
    }
    return 0;
}
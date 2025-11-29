#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char *readLineStd()
{
    char b[1024];
    if (!fgets(b, 1024, stdin))
        return NULL;
    int l = strlen(b);
    if (b[l - 1] == '\n')
        b[l - 1] = 0;
    char *p = (char *)malloc(l);
    strcpy(p, b);
    return p;
}
char *readLineFile(FILE *fp)
{
    char b[1024];
    if (!fgets(b, 1024, fp))
        return NULL;
    int l = strlen(b);
    if (b[l - 1] == '\n')
        b[l - 1] = 0;
    char *p = (char *)malloc(l);
    strcpy(p, b);
    return p;
}
void insertLine(char ***a, int *n, int *cap, int i, char *t)
{
    if (*n == *cap)
    {
        *cap = *cap * 2;
        *a = (char **)realloc(*a, (*cap) * sizeof(char *));
    }
    for (int k = *n; k > i; k--)
        (*a)[k] = (*a)[k - 1];
    (*a)[i] = t;
    (*n)++;
}
void deleteLine(char ***a, int *n, int i)
{
    free((*a)[i]);
    for (int k = i; k < (*n) - 1; k++)
        (*a)[k] = (*a)[k + 1];
    (*n)--;
}
void printAll(char **a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%s\n", a[i]);
}
void saveFile(char **a, int n)
{
    char name[100];
    printf("Enter filename to save: ");
    scanf("%s", name);
    getchar();
    FILE *fp = fopen(name, "w");
    if (!fp)
        return;
    for (int i = 0; i < n; i++)
        fprintf(fp, "%s\n", a[i]);
    fclose(fp);
}
void loadFile(char ***a, int *n, int *cap)
{
    char name[100];
    printf("Enter filename to load: ");
    scanf("%s", name);
    getchar();
    FILE *fp = fopen(name, "r");
    if (!fp)
        return;
    for (int i = 0; i < *n; i++)
        free((*a)[i]);
    *n = 0;
    while (1)
    {
        char *p = readLineFile(fp);
        if (!p)
            break;
        insertLine(a, n, cap, *n, p);
    }
    fclose(fp);
}
void shrink(char ***a, int *cap, int n)
{
    *cap = n;
    *a = (char **)realloc(*a, n * sizeof(char *));
}
int main()
{
    int cap = 5, n = 0;
    char **a = (char **)malloc(cap * sizeof(char *));
    while (1)
    {
        printf("\n1 Add Line\n2 Insert Line\n3 Delete Line\n4 Print\n5 Save\n6 Load\n7 Shrink\n8 Exit\nEnter choice: ");
        int ch;
        scanf("%d", &ch);
        getchar();

        if (ch == 1)
        {
            printf("Enter line: ");
            char *p = readLineStd();
            insertLine(&a, &n, &cap, n, p);
        }
        else if (ch == 2)
        {
            int i;
            printf("Enter index: ");
            scanf("%d", &i);
            getchar();
            if (i < 0 || i > n)
                continue;
            printf("Enter line: ");
            char *p = readLineStd();
            insertLine(&a, &n, &cap, i, p);
        }
        else if (ch == 3)
        {
            int i;
            printf("Enter index: ");
            scanf("%d", &i);
            getchar();
            if (i < 0 || i >= n)
                continue;
            deleteLine(&a, &n, i);
        }
        else if (ch == 4)
        {
            printAll(a, n);
        }
        else if (ch == 5)
        {
            saveFile(a, n);
        }
        else if (ch == 6)
        {
            loadFile(&a, &n, &cap);
        }
        else if (ch == 7)
        {
            shrink(&a, &cap, n);
        }
        else if (ch == 8)
        {
            break;
        }
    }
    for (int i = 0; i < n; i++)
        free(a[i]);
    free(a);
    return 0;
}
#include <stdio.h>
#include <string.h>
struct Book
{
    int id;
    int pop;
};
struct Book s[100];
int orderArr[100];
int n = 0;
int os = 0;
void moveFront(int k)
{
    int p = -1;
    for (int i = 0; i < os; i++)
    {
        if (orderArr[i] == k)
        {
            p = i;
            break;
        }
    }
    for (int i = p; i > 0; i--)
    {
        orderArr[i] = orderArr[i - 1];
    }
    orderArr[0] = k;
}
void removeLRU()
{
    int r = orderArr[os - 1];
    for (int i = r; i < n - 1; i++)
    {
        s[i] = s[i + 1];
    }
    for (int i = 0; i < os; i++)
    {
        if (orderArr[i] == r)
            continue;
        if (orderArr[i] > r)
            orderArr[i]--;
    }
    n--;
    os--;
}
int main()
{
    int cap, q;
    printf("Enter capacity and number of operations ");
    scanf("%d %d", &cap, &q);
    while (q--)
    {
        char op[10];
        printf("Enter operation ADD or ACCESS= ");
        scanf("%s", op);
        if (strcmp(op, "ADD") == 0)
        {
            int x, y;
            printf("Enter book ID and popularity: ");
            scanf("%d %d", &x, &y);

            int f = -1;
            for (int i = 0; i < n; i++)
            {
                if (s[i].id == x)
                {
                    f = i;
                    break;
                }
            }
            if (f != -1)
            {
                s[f].pop = y;
                moveFront(f);
            }
            else
            {
                if (n == cap)
                    removeLRU();
                s[n].id = x;
                s[n].pop = y;
                for (int i = os; i > 0; i--)
                {
                    orderArr[i] = orderArr[i - 1];
                }
                orderArr[0] = n;
                n++;
                os++;
            }
        }
        else
        {
            int x;
            printf("Enter book ID to access=");
            scanf("%d", &x);
            int f = -1;
            for (int i = 0; i < n; i++)
            {
                if (s[i].id == x)
                {
                    f = i;
                    break;
                }
            }
            if (f == -1)
                printf("-1\n");
            else
            {
                printf("%d\n", s[f].pop);
                moveFront(f);
            }
        }
    }
    return 0;
}
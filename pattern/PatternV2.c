#include <stdio.h>
#include <stdlib.h>

void triangle(int n, int m, char s, char r)
{
    int count = 0;
    for (int i = m; i <= n; i = i + 2)
    {
        for (int j = 0; j < (n - i) / 2; j++)
        {
            printf(" ");
        }
        for (int j = 0; j < i; j++)
        {
            if (count % 2 == 0)
            {
                printf("%c", s);
                count++;
            }
            else
            {
                printf("%c", r);
                count++;
            }
        }
        printf("\n");
    }
}

int main()
{
    printf("Enter a number: ");
    int number;
    scanf("%d", &number);
    if (number < 0)
    {
        printf("No Negative Numbers\n");
        return 1;
    }
    if (number % 2 == 0)
    {
        number--;
    }
    printf("Enter symbol to print: ");
    char s;
    scanf(" %c", &s);
    printf("Enter other symbol to print: ");
    char r;
    scanf(" %c", &r);

    triangle(number, 1, s, r);
    return 0;
}
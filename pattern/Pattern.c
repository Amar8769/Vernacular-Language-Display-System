#include <stdio.h>
#include <stdlib.h>

void triangle(int n, int m, char s)
{
    for (int i = m; i <= n; i = i + 2)
    {
        for (int j = 0; j < (n - i) / 2; j++)
        {
            printf(" ");
        }
        for (int j = 0; j < i; j++)
        {
            printf("%c", s);
        }
        printf("\n");
    }
}

void inverted_triangle(int n, int m, char s)
{
    for (int i = m; i >= 1; i = i - 2)
    {
        for (int j = 0; j < (n - i) / 2; j++)
        {
            printf(" ");
        }
        for (int j = 0; j < i; j++)
        {
            printf("%c", s);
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
    char symbol;
    scanf(" %c", &symbol);
    while (1)
    {
        printf("1. Triangle\n");
        printf("2. Inverted Triangle\n");
        printf("3. Diamond\n");
        printf("4. Hourglass\n");
        printf("5. Exit\n");
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1)
        {
            triangle(number, 1, symbol);
        }
        else if (choice == 2)
        {
            inverted_triangle(number, number, symbol);
        }
        else if (choice == 3)
        {
            triangle(number, 1, symbol);
            inverted_triangle(number, number - 2, symbol);
        }
        else if (choice == 4)
        {
            inverted_triangle(number, number, symbol);
            triangle(number, 3, symbol);
        }
        else if (choice == 5)
        {
            break;
        }
        else
        {
            printf("Enter a valid choice\n");
        }
    }
    return 0;
}
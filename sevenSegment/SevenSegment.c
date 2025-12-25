#include <stdio.h>
#include <string.h>
#include <ctype.h>

const char *digits[10][5] = {
    {" _ ",
     "| |",
     "|_|",
     "   "},
    {"   ",
     "  |",
     "  |",
     "   "},
    {" _ ",
     " _|",
     "|_ ",
     "   "},
    {" _ ",
     " _|",
     " _|",
     "   "},
    {"   ",
     "|_|",
     "  |",
     "   "},
    {" _ ",
     "|_ ",
     " _|",
     "   "},
    {" _ ",
     "|_ ",
     "|_|",
     "   "},
    {" _ ",
     "  |",
     "  |",
     "   "},
    {" _ ",
     "|_|",
     "|_|",
     "   "},
    {" _ ",
     "|_|",
     " _|",
     "   "}};

int main()
{
    char number[100];
    printf("Enter a number: ");
    scanf("%s", number);

    for (int row = 0; row < 4; row++)
    {
        for (int i = 0; i < strlen(number); i++)
        {
            if (isdigit(number[i]))
            {
                int digit = number[i] - '0';
                printf("%s ", digits[digit][row]);
            }
            else
            {
                printf("Enter an integer");
            }
        }
        printf("\n");
    }

    return 0;
}

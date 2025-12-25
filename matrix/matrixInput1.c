#include <stdio.h>
#include <string.h>

#define MAX_LINE 100

int ch_load(FILE *p, char ch, char output[7][6])
{
    char line[MAX_LINE];
    rewind(p);
    char label[20];
    sprintf(label, "TEXT: %c", ch);

    while (fgets(line, sizeof(line), p))
    {
        if (strncmp(line, label, strlen(label)) == 0)
        {
            for (int i = 0; i < 7; i++)
            {
                if (!fgets(output[i], 6, p))
                    return 0;
                fgets(line, sizeof(line), p);
            }
            fgets(line, sizeof(line), p);

            return 1;
        }
    }

    return 0;
}

int main()
{
    char input[100];
    char display_chars[100];
    char char_matrix[100][7][6];
    int count = 0;
    char def;

    FILE *p = fopen("alpha.txt", "r");
    if (!p)
    {
        printf("File not found.\n");
        return 1;
    }

    printf("Enter default character: ");
    scanf(" %c", &def);
    getchar();

    printf("Enter one character:\n");

    while (1)
    {
        printf("Enter character %d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
            break;

        char current = input[0];
        if (current == ' ')
        {
            for (int j = 0; j < 7; j++)
                strcpy(char_matrix[count][j], "     ");
            display_chars[count] = ' ';
            count++;
            continue;
        }

        char custom;

        printf("Use default character '%c' for '%c': (y/n): ", def, current);
        char choice;
        scanf(" %c", &choice);
        getchar();

        if (choice == 'y' || choice == 'Y')
            custom = def;
        else
        {
            printf("Enter custom character for '%c': ", current);
            scanf(" %c", &custom);
            getchar();
        }

        if (!ch_load(p, current, char_matrix[count]))
        {
            printf("Character '%c' not found\n", current);
            for (int j = 0; j < 7; j++)
                strcpy(char_matrix[count][j], "     ");
        }

        input[count] = current;
        display_chars[count] = custom;
        count++;
    }

    for (int row = 0; row < 7; row++)
    {
        for (int i = 0; i < count; i++)
        {
            for (int k = 0; k < strlen(char_matrix[i][row]); k++)
            {
                if (char_matrix[i][row][k] == '#')
                    printf("%c", display_chars[i]);
                else
                    printf(" ");
            }
            printf("  ");
        }
        printf("\n");
    }

    fclose(p);
    return 0;
}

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
    char char_matrix[100][7][6];
    int count = 0;

    FILE *p = fopen("alpha.txt", "r");
    if (!p)
    {
        printf("File not found.\n");
        return 1;
    }

    char ch;
    char custom_chars[100] = {0};

    printf("Enter default character to display: ");
    scanf(" %c", &ch);
    getchar();

    printf("Enter your text: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    char override_map[128] = {0};

    printf("Enter characters to override (e.g., H - $, O - @): ");
    char override[200];
    fgets(override, sizeof(override), stdin);

    char orig, repl;
    char *token = strtok(override, ",");

    while (token)
    {
        if (sscanf(token, " %c - %c", &orig, &repl) == 2)
        {
            override_map[(int)orig] = repl;
        }
        token = strtok(NULL, ",");
    }

    for (int i = 0; i < strlen(input); i++)
    {
        if (!ch_load(p, input[i], char_matrix[count]))
        {
            printf("Character '%c' not found in file.\n", input[i]);
            for (int j = 0; j < 7; j++)
                strcpy(char_matrix[count][j], "     ");
        }
        count++;
    }

    for (int row = 0; row < 7; row++)
    {
        for (int i = 0; i < count; i++)
        {

            for (int k = 0; k < strlen(char_matrix[i][row]); k++)
            {
                if (char_matrix[i][row][k] == '#')
                {
                    char display_char = override_map[(int)input[i]] ? override_map[(int)input[i]] : ch;
                    printf("%c", display_char);
                }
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

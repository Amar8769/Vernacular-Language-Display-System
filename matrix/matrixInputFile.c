#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_LINE 100

int ch_load(FILE *p, const char *all_char, char output[7][6])
{
    char line[MAX_LINE];
    rewind(p);
    char label[32];
    sprintf(label, "TEXT: %s", all_char);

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
    setlocale(LC_ALL, "");

    char input[400];
    char char_matrix[100][7][6];
    int count = 0;

    FILE *f = fopen("input.txt", "r");
    if (!f)
    {
        printf("input.txt not found.\n");
        return 1;
    }

    fgets(input, sizeof(input), f);
    fclose(f);
    input[strcspn(input, "\n")] = 0;

    for (int i = 0; input[i] != '\0';)
    {
        char all_char[5] = {0};
        unsigned char c = input[i];
        int len = 1;

        if ((c & 0xF8) == 0xF0)
            len = 4;
        else if ((c & 0xF0) == 0xE0)
            len = 3;
        else if ((c & 0xE0) == 0xC0)
            len = 2;

        strncpy(all_char, &input[i], len);
        all_char[len] = '\0';

        FILE *p = fopen("alpha.txt", "r");
        if (!p)
        {
            printf("alpha.txt not found.\n");
            return 1;
        }

        if (!ch_load(p, all_char, char_matrix[count]))
        {
            printf("Character not found: %s\n", all_char);
            for (int j = 0; j < 7; j++)
                strcpy(char_matrix[count][j], "     ");
        }
        fclose(p);

        i += len;
        count++;
    }

    for (int row = 0; row < 7; row++)
    {
        for (int i = 0; i < count; i++)
        {
            for (int k = 0; k < strlen(char_matrix[i][row]); k++)
            {
                if (char_matrix[i][row][k] == '#')
                    printf("#");
                else
                    printf(" ");
            }
            printf("  ");
        }
        printf("\n");
    }

    return 0;
}

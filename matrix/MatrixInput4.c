#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    char *input = argv[1];
    char char_matrix[100][7][6];
    int count = 0;

    FILE *p = fopen("alpha.txt", "r");
    if (!p)
    {
        printf("Font file 'alpha.txt' not found.\n");
        return 1;
    }

    for (int i = 0; i < strlen(input); i++)
    {
        if (!ch_load(p, input[i], char_matrix[count]))
        {
            for (int j = 0; j < 7; j++)
                strcpy(char_matrix[count][j], "     ");
        }
        count++;
    }

    for (int row = 0; row < 7; row++)
    {
        for (int i = 0; i < count; i++)
        {
            printf("%s  ", char_matrix[i][row]);
        }
        printf("\n");
    }

    fclose(p);
    return 0;
}

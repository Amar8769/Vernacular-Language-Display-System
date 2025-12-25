#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_LINE 100

// load character data from file
int ch_load(FILE *p, wchar_t *wchars, char output[15][11])
{
    char line[MAX_LINE];
    rewind(p);

    char label[40];
    char utf8_char[10];

    // Convert wide character to UTF-8
    int len = WideCharToMultiByte(CP_UTF8, 0, wchars, -1, utf8_char, sizeof(utf8_char), NULL, NULL);
    if (len <= 0)
    {
        wprintf(L"Failed to convert char to UTF-8: %lc\n", wchars[0]);
        return 0;
    }

    utf8_char[len] = '\0';
    sprintf(label, "TEXT: %s", utf8_char);

    // Debug print
    wprintf(L"Searching for: %hs\n", label);

    while (fgets(line, sizeof(line), p))
    {
        if (strncmp(line, label, strlen(label)) == 0)
        {
            int row = 0;

            while (fgets(line, sizeof(line), p))
            {
                // Check if line begins with "TEXT:"
                if (strncmp(line, "TEXT:", 5) == 0)
                {
                    // cursor to start of the file
                    fseek(p, -strlen(line), SEEK_CUR);
                    break;
                }

                // Trim newline characters
                line[strcspn(line, "\r\n")] = '\0';

                if (row < 15)
                {
                    strncpy(output[row], line, 11);
                    output[row][11] = '\0';
                    row++;
                }
            }

            return 1;
        }
    }

    printf("Character not found in file: %hs\n", label);
    return 0;
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD written, charsRead;

    wchar_t wstr[100];
    char char_matrix[100][15][11];

    char custom_chars[100] = {0};
    int count = 0;

    FILE *p = fopen("alpha.txt", "r");
    if (!p)
    {
        WriteConsoleW(hOut, L"File not found.\n", 17, &written, NULL);
        return 1;
    }

    WriteConsoleW(hOut, L"Enter default character to display: ", 37, &written, NULL);
    char ch;
    scanf(" %c", &ch);
    getchar();

    // Read input
    WriteConsoleW(hOut, L"Enter your text (Unicode): ", 28, &written, NULL);
    FlushConsoleInputBuffer(hIn);
    if (ReadConsoleW(hIn, wstr, 100, &charsRead, NULL))
    {
        if (charsRead > 0 && wstr[charsRead - 1] == L'\n')
            wstr[charsRead - 1] = L'\0';
        if (charsRead > 1 && wstr[charsRead - 2] == L'\r')
            wstr[charsRead - 2] = L'\0';

        WriteConsoleW(hOut, L"\nReceived input: ", 18, &written, NULL);
        WriteConsoleW(hOut, wstr, wcslen(wstr), &written, NULL);
        WriteConsoleW(hOut, L"\n\n", 2, &written, NULL);
    }
    else
    {
        WriteConsoleW(hOut, L"Error reading input.\n", 22, &written, NULL);
        return 1;
    }

    // Ask for custom overrides
    WriteConsoleW(hOut, L"Enter custom (e.g. 1 - $, 5 - d): ", 34, &written, NULL);
    char override[200];
    fgets(override, sizeof(override), stdin);

    int pos;
    char sym;
    char *token = strtok(override, ",");
    while (token)
    {
        if (sscanf(token, " %d - %c", &pos, &sym) == 2 && pos > 0 && pos <= wcslen(wstr))
        {
            custom_chars[pos - 1] = sym;
        }
        token = strtok(NULL, ",");
    }

    // Iterate over wide characters with surrogate pair support
    int i = 0;
    while (i < wcslen(wstr))
    {
        wchar_t wchar_buf[3];
        int wchar_len = 1;

        if (i + 1 < wcslen(wstr) &&
            wstr[i] >= 0xD800 && wstr[i] <= 0xDBFF &&
            wstr[i + 1] >= 0xDC00 && wstr[i + 1] <= 0xDFFF)
        {
            // Surrogate pair
            // Note: surrogate pairs are 2 wide characters that represent a single Unicode character
            if (count >= 100)
            {
                wchar_buf[0] = wstr[i];
                wchar_buf[1] = wstr[i + 1];
                wchar_len = 2;
            }
        }
        else
        {
            wchar_buf[0] = wstr[i];
        }
        wchar_buf[wchar_len] = L'\0';

        if (!ch_load(p, wchar_buf, char_matrix[count]))
        {
            for (int j = 0; j < 15; j++)
                strcpy(char_matrix[count][j], "     ");
        }

        count++;
        i += wchar_len;
    }

    // Print output
    for (int row = 0; row < 7; row++)
    {
        for (int i = 0; i < count; i++)
        {
            for (int k = 0; k < strlen(char_matrix[i][row]); k++)
            {
                if (char_matrix[i][row][k] == '#')
                {
                    char display_char = custom_chars[i] ? custom_chars[i] : ch;
                    printf("%c", display_char);
                }
                else
                {
                    printf(" ");
                }
            }
            printf("  ");
        }
        printf("\n");
    }

    WriteConsoleW(hOut, L"\nDisplay complete.\n", 19, &written, NULL);
    fclose(p);
    return 0;
}

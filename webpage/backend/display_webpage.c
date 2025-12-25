#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_CH 50
#define MAX_LEN 300
#define MAX_LINES 100
#define MAX_TOK 60

#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004

// Enable ANSI escape sequences in Windows terminal
void enableVirtualTerminal()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

// Enum for matra positions
typedef enum
{
    NONE,
    BEFORE,
    AFTER,
    ABOVE,
    BELOW,
    BEFORE_ABOVE,
    ABOVE_AFTER
} Pos;

// Matra key and its position
typedef struct
{
    char key[MAX_TOK];
    Pos pos;
} Matra;

// Defined matra mappings
Matra matras[] = {
    {"q", BELOW},
    {"w", BELOW},
    {"S", ABOVE},
    {"s", ABOVE},
    {"f", BEFORE_ABOVE},
    {"h", ABOVE_AFTER},
    {"k", AFTER}};
int matra_count = sizeof(matras) / sizeof(matras[0]);

// Character blocks read from file
char blocks[MAX_CH][MAX_LINES][MAX_LEN];
int block_lines[MAX_CH];

char pixel = '#';
int scale_x = 1, scale_y = 1;

// Get matra position for a key (only in Hindi)
Pos get_pos(const char *key, const char *lang)
{
    if (lang == NULL || strcmp(lang, "hindi") != 0)
        return NONE;
    for (int i = 0; i < matra_count; i++)
        if (strcmp(matras[i].key, key) == 0)
            return matras[i].pos;
    return NONE;
}

// Scale a line horizontally
void scale_line(const char *in, char *out)
{
    int k = 0;
    for (int i = 0; in[i]; i++)
        for (int j = 0; j < scale_x; j++)
            out[k++] = in[i];
    out[k] = '\0';
}

// Scale an entire block
void scale_block(char in[MAX_LINES][MAX_LEN], int in_lines,
                 char out[MAX_LINES][MAX_LEN], int *out_lines)
{
    int k = 0;
    for (int i = 0; i < in_lines; i++)
    {
        char scaled[MAX_LEN];
        scale_line(in[i], scaled);
        for (int j = 0; j < scale_y; j++)
            strncpy(out[k++], scaled, MAX_LEN);
    }
    *out_lines = k;
}

// Load a block for a key from file
void load_block(FILE *fp, const char *key, int idx)
{
    char line[MAX_LEN], pat[100];
    sprintf(pat, "TEXT: %s", key);
    int found = 0, li = 0;
    rewind(fp);

    while (fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, "TEXT:", 5) == 0)
        {
            if (found)
                break;
            if (strncmp(line, pat, strlen(pat)) == 0)
                found = 1;
            continue;
        }
        if (found && li < MAX_LINES)
        {
            line[strcspn(line, "\r\n")] = '\0';
            for (int j = 0; j < strlen(line); j++)
                if (line[j] == '*')
                    line[j] = pixel;
            strncpy(blocks[idx][li++], line, MAX_LEN);
        }
    }

    if (!found)
    {
        strncpy(blocks[idx][0], "[?]", MAX_LEN);
        block_lines[idx] = 1;
    }
    else
    {
        block_lines[idx] = li;
    }
}

// Merge base and matra blocks depending on position
void merge_blocks(char out[MAX_LINES][MAX_LEN], int *olines,
                  char base[MAX_LINES][MAX_LEN], int b_lines,
                  char matra[MAX_LINES][MAX_LEN], int m_lines, Pos pos)
{
    if (pos == BEFORE_ABOVE)
    {
        int a_lines = 4;
        int s_lines = m_lines - a_lines;
        int total = a_lines + (b_lines > s_lines ? b_lines : s_lines);

        for (int i = 0; i < total; i++)
        {
            char line[MAX_LEN] = "";
            if (i < a_lines)
                snprintf(line, MAX_LEN, "%s", matra[i]);
            else if (i - a_lines < s_lines && i - a_lines < b_lines)
                snprintf(line, MAX_LEN, "%-8s%s", matra[i], base[i - a_lines]);
            else if (i - a_lines < s_lines)
                snprintf(line, MAX_LEN, "%s", matra[i]);
            else if (i - a_lines < b_lines)
                snprintf(line, MAX_LEN, "%8s%s", "", base[i - a_lines]);
            snprintf(out[i], MAX_LEN, "%s", line);
        }
        *olines = total;
        return;
    }

    if (pos == ABOVE_AFTER)
    {
        int total = m_lines + b_lines;
        for (int i = 0; i < m_lines; i++)
            snprintf(out[i], MAX_LEN, "%s", matra[i]);
        for (int i = 0; i < b_lines; i++)
        {
            char line[MAX_LEN] = "";
            snprintf(line, MAX_LEN, "%s %s", base[i], matra[i % m_lines]);
            snprintf(out[m_lines + i], MAX_LEN, "%s", line);
        }
        *olines = total;
        return;
    }

    int max = (pos == ABOVE || pos == BELOW) ? (b_lines + m_lines)
                                             : (b_lines > m_lines ? b_lines : m_lines);

    switch (pos)
    {
    case AFTER:
    case BEFORE:
        for (int i = 0; i < max; i++)
        {
            char *b = (i < b_lines) ? base[i] : "";
            char *m = (i < m_lines) ? matra[i] : "";
            snprintf(out[i], MAX_LEN, (pos == AFTER ? "%s %s" : "%s %s"), b, m);
        }
        break;
    case ABOVE:
        for (int i = 0; i < m_lines; i++)
            snprintf(out[i], MAX_LEN, "%s", matra[i]);
        for (int i = 0; i < b_lines; i++)
            snprintf(out[m_lines + i], MAX_LEN, "%s", base[i]);
        break;
    case BELOW:
        for (int i = 0; i < b_lines; i++)
            snprintf(out[i], MAX_LEN, "%s", base[i]);
        for (int i = 0; i < m_lines; i++)
            snprintf(out[b_lines + i], MAX_LEN, "%s", matra[i]);
        break;
    default:
        for (int i = 0; i < max; i++)
            snprintf(out[i], MAX_LEN, "%s", (i < b_lines ? base[i] : ""));
    }

    *olines = max;
}

int main(int argc, char *argv[])
{
    enableVirtualTerminal();

    if (argc < 3)
    {
        printf("Usage: %s <text> <language> [char] [scale_x] [scale_y]\n", argv[0]);
        return 1;
    }

    const char *text = argv[1];
    const char *lang = argv[2];

    if (argc >= 4 && strlen(argv[3]) > 0)
        pixel = argv[3][0];
    if (argc >= 5)
        scale_x = atoi(argv[4]);
    if (argc >= 6)
        scale_y = atoi(argv[5]);

    if (scale_x <= 0)
        scale_x = 1;
    if (scale_y <= 0)
        scale_y = 1;

    FILE *fp = NULL, *mfp = NULL;

    if (strcmp(lang, "english") == 0)
        fp = fopen("english.txt", "r");
    else if (strcmp(lang, "hindi") == 0)
    {
        fp = fopen("hindi.txt", "r");
        mfp = fopen("matra.txt", "r");
    }
    else
    {
        printf("Invalid language.\n");
        return 1;
    }

    if (!fp || (strcmp(lang, "hindi") == 0 && !mfp))
    {
        perror("Error opening file");
        return 1;
    }

    char tokens[MAX_CH][MAX_TOK];
    int token_count = 0;

    for (int i = 0; i < strlen(text);)
    {
        if (text[i] == ':')
        {
            int j = i + 1;
            while (text[j] && text[j] != ':' && (j - i) < MAX_TOK - 1)
                j++;
            if (text[j] == ':')
            {
                int len = j - i + 1;
                strncpy(tokens[token_count], &text[i], len);
                tokens[token_count][len] = '\0';
                token_count++;
                i = j + 1;
                continue;
            }
        }
        tokens[token_count][0] = text[i];
        tokens[token_count][1] = '\0';
        token_count++;
        i++;
    }

    char final[MAX_CH][MAX_LINES][MAX_LEN];
    int final_lines[MAX_CH], out_count = 0;

    for (int i = 0; i < token_count; i++)
    {
        Pos p = get_pos(tokens[i], lang);

        char temp[MAX_LINES][MAX_LEN];
        int lines;
        int idx;

        if (strcmp(lang, "hindi") == 0 && p != NONE)
        {
            idx = MAX_CH - 1;
            load_block(mfp, tokens[i], idx);
        }
        else
        {
            idx = out_count;
            load_block(fp, tokens[i], idx);
        }

        memcpy(temp, blocks[idx], sizeof(temp));
        lines = block_lines[idx];

        if (strcmp(temp[0], "[?]") == 0)
        {
            printf("Matra or character '%s' not found\n", tokens[i]);
            continue;
        }

        char scaled[MAX_LINES][MAX_LEN];
        int slines;
        scale_block(temp, lines, scaled, &slines);

        if (p != NONE && out_count > 0)
        {
            char merged[MAX_LINES][MAX_LEN];
            int ml;
            merge_blocks(merged, &ml, final[out_count - 1], final_lines[out_count - 1], scaled, slines, p);
            memcpy(final[out_count - 1], merged, sizeof(merged));
            final_lines[out_count - 1] = ml;
        }
        else
        {
            memcpy(final[out_count], scaled, sizeof(scaled));
            final_lines[out_count] = slines;
            out_count++;
        }
    }

    fclose(fp);
    if (mfp)
        fclose(mfp);

    FILE *outfp = fopen("output.txt", "w");
    if (!outfp)
    {
        printf("Error opening output.txt\n");
        return 1;
    }

    int maxl = 0;
    for (int i = 0; i < out_count; i++)
        if (final_lines[i] > maxl)
            maxl = final_lines[i];

    int cell_width = scale_x * 5 + 2;

    for (int row = 0; row < maxl; row++)
    {
        for (int i = 0; i < out_count; i++)
        {
            if (row < final_lines[i])
                fprintf(outfp, "%-*s", cell_width, final[i][row]);
            else
                fprintf(outfp, "%-*s", cell_width, "");
        }
        fprintf(outfp, "\n");
    }

    fclose(outfp);
    return 0;
}

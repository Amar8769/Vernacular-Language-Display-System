#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_CH 50
#define MAX_LEN 100
#define MAX_LINES 30
#define MAX_TOK 60

#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
void enableVirtualTerminal()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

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

typedef struct
{
    char key[MAX_TOK];
    Pos pos;
} Matra;

Matra matras[] = {
    {"q", BELOW},
    {"w", BELOW},
    {"S", ABOVE},
    {"s", ABOVE},
    {"f", BEFORE_ABOVE},
    {"h", ABOVE_AFTER},
    {"k", AFTER}};
int mcount = sizeof(matras) / sizeof(matras[0]);

char blocks[MAX_CH][MAX_LINES][MAX_LEN];
int blines[MAX_CH];

char draw_char = '#';
int scale_x = 1, scale_y = 1;

Pos get_pos(const char *key)
{
    for (int i = 0; i < mcount; i++)
        if (strcmp(matras[i].key, key) == 0)
            return matras[i].pos;
    return NONE;
}

void get_blk(FILE *fp, const char *key, int idx)
{
    char line[MAX_LEN], pat[100];
    sprintf(pat, "TEXT: %s", key);
    int fnd = 0, li = 0;
    rewind(fp);

    while (fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, "TEXT:", 5) == 0)
        {
            if (fnd)
                break;
            if (strncmp(line, pat, strlen(pat)) == 0)
                fnd = 1;
            continue;
        }
        if (fnd && li < MAX_LINES)
        {
            line[strcspn(line, "\r\n")] = '\0';
            for (int j = 0; j < strlen(line); j++)
                if (line[j] == '*')
                    line[j] = draw_char;
            strncpy(blocks[idx][li++], line, MAX_LEN);
        }
    }

    if (!fnd)
    {
        strncpy(blocks[idx][0], "[?]", MAX_LEN);
        blines[idx] = 1;
    }
    else
    {
        blines[idx] = li;
    }
}

void merge(char out[MAX_LINES][MAX_LEN], int *olines,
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

    const char *input = argv[1];
    const char *lang = argv[2];

    if (argc >= 4 && strlen(argv[3]) > 0)
        draw_char = argv[3][0];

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
    {
        fp = fopen("english.txt", "r");
    }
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

    char toks[MAX_CH][MAX_TOK];
    int tcount = 0;
    for (int i = 0; i < strlen(input);)
    {
        if (input[i] == ':')
        {
            int j = i + 1;
            while (input[j] && input[j] != ':' && (j - i) < MAX_TOK - 1)
                j++;
            if (input[j] == ':')
            {
                int len = j - i + 1;
                strncpy(toks[tcount], &input[i], len);
                toks[tcount][len] = '\0';
                tcount++;
                i = j + 1;
                continue;
            }
        }
        toks[tcount][0] = input[i];
        toks[tcount][1] = '\0';
        tcount++;
        i++;
    }

    char fin[MAX_CH][MAX_LINES][MAX_LEN];
    int flines[MAX_CH], fout = 0;

    for (int i = 0; i < tcount; i++)
    {
        Pos p = get_pos(toks[i]);

        if (strcmp(lang, "hindi") == 0 && p != NONE && fout > 0)
        {
            char mblk[MAX_LINES][MAX_LEN];
            int ml;
            int tidx = MAX_CH - 1;

            get_blk(mfp, toks[i], tidx);
            memcpy(mblk, blocks[tidx], sizeof(mblk));
            ml = blines[tidx];

            if (strcmp(mblk[0], "[?]") == 0)
            {
                printf("\u26A0 Warning: Matra '%s' not found in matra.txt\n", toks[i]);
                continue;
            }

            char merged[MAX_LINES][MAX_LEN];
            int mc;

            merge(merged, &mc, fin[fout - 1], flines[fout - 1], mblk, ml, p);
            memcpy(fin[fout - 1], merged, sizeof(merged));
            flines[fout - 1] = mc;
        }
        else
        {
            get_blk(fp, toks[i], fout);
            memcpy(fin[fout], blocks[fout], sizeof(blocks[fout]));
            flines[fout] = blines[fout];
            fout++;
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
    for (int i = 0; i < fout; i++)
        if (flines[i] > maxl)
            maxl = flines[i];

    int cell_width = scale_x * 5 + 2;

    for (int row = 0; row < maxl; row++)
    {
        for (int i = 0; i < fout; i++)
        {
            if (row < flines[i])
                fprintf(outfp, "%-*s", cell_width, fin[i][row]);
            else
                fprintf(outfp, "%-*s", cell_width, "");
        }
        fprintf(outfp, "\n");
    }

    fclose(outfp);
    return 0;
}
#include <stdio.h>
#include <windows.h>

// Define if missing
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004

void enableVirtualTerminal()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;

    // Get current console mode
    GetConsoleMode(hOut, &dwMode);

    // Enable VT processing
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

void printMatrix(char ch)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%c ", ch);
        }
        printf("\n");
    }
}

void moveCursorUp(int lines)
{
    printf("\033[%dA", lines); // ANSI escape to move cursor up
}

int main()
{
    enableVirtualTerminal(); // Enable ANSI escape processing

    for (int i = 0; i < 5; i++)
    {
        printMatrix(i % 2 == 0 ? '#' : '@');
        Sleep(500);
        moveCursorUp(5);
    }

    return 0;
}

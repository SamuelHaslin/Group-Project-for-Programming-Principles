// File:    input.c
// Author:  Dubem Obinna-Esiowu
// Purpose: Implements the safe keyboard input functions

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "input.h"
#include "validation.h"

int readLine(char* buffer, int size)
{
    size_t length;
    int ch;

    if (buffer == NULL || size <= 1)
    {
        return 0;
    }

    if (fgets(buffer, size, stdin) == NULL)
    {
        return 0;                       // input ended
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';      // remove the Enter
        return 1;
    }

    // The line was too long for the buffer: throw away the rest of it
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    return 0;
}

int parseInt(const char* text, int* value)
{
    char* end = NULL;
    long number;

    if (text == NULL || value == NULL)
    {
        return 0;
    }

    errno = 0;
    number = strtol(text, &end, 10);

    if (end == text)
    {
        return 0;                       // no digits at all
    }

    if (errno == ERANGE || number > INT_MAX || number < INT_MIN)
    {
        return 0;                       // too big for an int
    }

    while (*end == ' ' || *end == '\t')
    {
        end++;                          // allow spaces after the number
    }

    if (*end != '\0')
    {
        return 0;                       // extra characters such as "12abc"
    }

    *value = (int)number;
    return 1;
}

int promptInt(const char* prompt, int min, int max, int* value)
{
    char line[64];
    int number;

    if (prompt == NULL || value == NULL)
    {
        return 0;
    }

    for (;;)
    {
        printf("%s", prompt);

        if (!readLine(line, sizeof(line)))
        {
            if (feof(stdin))
            {
                return 0;
            }
            printf("That entry is too long. Please try again.\n");
            continue;
        }

        if (!parseInt(line, &number))
        {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        if (number < min || number > max)
        {
            printf("Please enter a number from %d to %d.\n", min, max);
            continue;
        }

        *value = number;
        return 1;
    }
}

int promptName(const char* prompt, char* buffer, int size)
{
    char line[100];

    if (prompt == NULL || buffer == NULL || size <= MAX_NAME_LENGTH)
    {
        return 0;
    }

    for (;;)
    {
        printf("%s", prompt);

        if (!readLine(line, sizeof(line)))
        {
            if (feof(stdin))
            {
                return 0;
            }
            printf("That entry is too long. Please try again.\n");
            continue;
        }

        if (!isValidName(line))
        {
            printf("Invalid name. Use 1 to %d letters, hyphens or apostrophes "
                "(no spaces or digits).\n", MAX_NAME_LENGTH);
            continue;
        }

        strcpy_s(buffer, size, line);
        return 1;
    }
}
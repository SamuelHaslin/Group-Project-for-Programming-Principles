// File:    validation.c
// Author:  Dubem Obinna-Esiowu
// Purpose: Implements the validation functions

#include <ctype.h>
#include <string.h>
#include "validation.h"

int isValidName(const char* name)
{
    size_t length;
    size_t i;
    unsigned char c;

    if (name == NULL)
    {
        return 0;
    }

    length = strlen(name);
    if (length == 0 || length > MAX_NAME_LENGTH)
    {
        return 0;
    }

    for (i = 0; i < length; i++)
    {
        c = (unsigned char)name[i];
        if (!isalpha(c) && c != '-' && c != '\'')
        {
            return 0;
        }
    }

    return 1;
}
// update.c
// Author: Dubem Obinna-Esiowu
// Purpose: Updates a student by loading all students into an array,
//          changing the one that matches, and saving the array back.

#include <stdio.h>
#include <string.h>
#include "update.h"
#include "studentfile.h"
#include "validation.h"

int updateStudentRecord(int studentID, const char* newFirstName, const char* newLastName)
{
    struct Student list[MAX_STUDENTS];
    int complete = 0;
    int count = 0;
    int position = -1;   // -1 means "not found yet"
    int i = 0;

    // Check the new names first, before touching any file.
    if (!isValidName(newFirstName) || !isValidName(newLastName))
    {
        return UPDATE_INVALID_INPUT;
    }

    count = loadStudents(list, MAX_STUDENTS, &complete);

    // If we could not read the WHOLE file, we must not save it back,
    // or the students we did not read would be erased.
    if (count < 0 || !complete)
    {
        return UPDATE_FILE_ERROR;
    }

    for (i = 0; i < count; i++)
    {
        if (list[i].studentID == studentID)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        return UPDATE_NOT_FOUND;
    }

    strcpy_s(list[position].firstName, sizeof(list[position].firstName), newFirstName);
    strcpy_s(list[position].lastName, sizeof(list[position].lastName), newLastName);

    if (!saveStudents(list, count))
    {
        return UPDATE_FILE_ERROR;
    }

    return UPDATE_OK;
}
// search.c
// Author: Dubem Obinna-Esiowu
// Purpose: Reads students.txt one line at a time until the wanted student
//          is found. Reading stops early, so large files are fine.

#include <stdio.h>
#include <string.h>
#include "search.h"
#include "studentfile.h"

int findStudentById(int searchID, struct Student* found)
{
    FILE* fptr = NULL;
    struct Student student;
    errno_t err = 0;

    if (found == NULL)
    {
        return 0;
    }

    err = fopen_s(&fptr, STUDENT_FILE, "r");
    if (err != 0 || fptr == NULL)
    {
        return 0;
    }

    // fscanf_s returns 3 while each line gives an ID and two names.
    while (fscanf_s(fptr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        if (student.studentID == searchID)
        {
            *found = student;   // copy the whole student to the caller
            fclose(fptr);
            return 1;
        }
    }

    fclose(fptr);
    return 0;
}

int findStudentByName(const char* firstName, const char* lastName, struct Student* found)
{
    FILE* fptr = NULL;
    struct Student student;
    errno_t err = 0;

    if (firstName == NULL || lastName == NULL || found == NULL)
    {
        return 0;
    }

    err = fopen_s(&fptr, STUDENT_FILE, "r");
    if (err != 0 || fptr == NULL)
    {
        return 0;
    }

    while (fscanf_s(fptr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        // strcmp gives 0 when the two texts are exactly the same.
        if (strcmp(student.firstName, firstName) == 0 &&
            strcmp(student.lastName, lastName) == 0)
        {
            *found = student;
            fclose(fptr);
            return 1;
        }
    }

    fclose(fptr);
    return 0;
}
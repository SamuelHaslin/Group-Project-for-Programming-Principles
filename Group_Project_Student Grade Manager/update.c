// File:    update.c
// Author:  Dubem Obinna-Esiowu
// Purpose: Implements updateStudentRecord

#include <stdio.h>
#include <string.h>
#include "student.h"
#include "validation.h"
#include "update.h"

// The student file name must match student.c
#define UPDATE_STUDENT_FILE "students.txt"
#define UPDATE_TEMP_FILE    "students_update_temp.txt"

int updateStudentRecord(int studentID, const char* newFirstName,
    const char* newLastName)
{
    FILE* inPtr = NULL;
    FILE* tempPtr = NULL;
    struct Student student;
    int found = 0;

    if (!isValidName(newFirstName) || !isValidName(newLastName))
    {
        return UPDATE_INVALID_INPUT;
    }

    if (fopen_s(&inPtr, UPDATE_STUDENT_FILE, "r") != 0 || inPtr == NULL)
    {
        return UPDATE_FILE_ERROR;
    }

    if (fopen_s(&tempPtr, UPDATE_TEMP_FILE, "w") != 0 || tempPtr == NULL)
    {
        fclose(inPtr);
        return UPDATE_FILE_ERROR;
    }

    while (fscanf_s(inPtr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        if (student.studentID == studentID)
        {
            found = 1;
            strcpy_s(student.firstName, sizeof(student.firstName), newFirstName);
            strcpy_s(student.lastName, sizeof(student.lastName), newLastName);
        }

        // Every record is copied; only the matching one has changed
        fprintf(tempPtr, "%d %s %s\n",
            student.studentID, student.firstName, student.lastName);
    }

    fclose(inPtr);
    fclose(tempPtr);

    if (!found)
    {
        remove(UPDATE_TEMP_FILE);
        return UPDATE_NOT_FOUND;
    }

    if (remove(UPDATE_STUDENT_FILE) != 0)
    {
        remove(UPDATE_TEMP_FILE);
        return UPDATE_FILE_ERROR;
    }

    if (rename(UPDATE_TEMP_FILE, UPDATE_STUDENT_FILE) != 0)
    {
        return UPDATE_FILE_ERROR;
    }

    return UPDATE_OK;
}
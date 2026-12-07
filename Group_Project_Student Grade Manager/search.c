// File:    search.c
// Author:  Dubem Obinna-Esiowu
// Purpose: Implements the student search functions

#include <stdio.h>
#include <string.h>
#include "search.h"

// Must match the file name used in student.c
#define SEARCH_STUDENT_FILE "students.txt"

int findStudentById(int searchID, struct Student* found)
{
    FILE* fp = NULL;
    struct Student student;

    if (found == NULL)
    {
        return 0;
    }

    if (fopen_s(&fp, SEARCH_STUDENT_FILE, "r") != 0 || fp == NULL)
    {
        return 0;
    }

    while (fscanf_s(fp, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        if (student.studentID == searchID)
        {
            *found = student;      // copy the whole record out
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int findStudentByName(const char* firstName, const char* lastName,
    struct Student* found)
{
    FILE* fp = NULL;
    struct Student student;

    if (firstName == NULL || lastName == NULL || found == NULL)
    {
        return 0;
    }

    if (fopen_s(&fp, SEARCH_STUDENT_FILE, "r") != 0 || fp == NULL)
    {
        return 0;
    }

    while (fscanf_s(fp, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        if (_stricmp(student.firstName, firstName) == 0 &&
            _stricmp(student.lastName, lastName) == 0)
        {
            *found = student;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
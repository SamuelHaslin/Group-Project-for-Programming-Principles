// File:    validation.c
// Author:  Dubem Obinna-Esiowu
// Purpose: Implements the validation functions

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "validation.h"

// Must match the file name used in student.c
#define VALIDATION_STUDENT_FILE "students.txt"

// Reads one line of the student file.
// Returns 1 if the line was a good record, 0 if the line is badly
// formatted, and -1 at the end of the file.
static int readRecordLine(FILE* fp, struct Student* student)
{
    char line[200];

    if (fgets(line, sizeof(line), fp) == NULL)
    {
        return -1;
    }

    if (sscanf_s(line, "%d %49s %49s",
        &student->studentID,
        student->firstName, (unsigned)sizeof(student->firstName),
        student->lastName, (unsigned)sizeof(student->lastName)) == 3)
    {
        return 1;
    }

    return 0;
}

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

int isValidStudentId(int id)
{
    return (id >= MIN_STUDENT_ID && id <= MAX_STUDENT_ID);
}

int isValidStudent(const struct Student* student)
{
    if (student == NULL)
    {
        return 0;
    }

    return isValidStudentId(student->studentID)
        && isValidName(student->firstName)
        && isValidName(student->lastName);
}

int validateAllStudents(void)
{
    FILE* outerPtr = NULL;
    FILE* innerPtr = NULL;
    struct Student student;
    struct Student other;
    int outerStatus;
    int innerStatus;
    int lineNumber = 0;
    int timesSeen;
    int problems = 0;

    if (fopen_s(&outerPtr, VALIDATION_STUDENT_FILE, "r") != 0 || outerPtr == NULL)
    {
        return -1;
    }

    while ((outerStatus = readRecordLine(outerPtr, &student)) != -1)
    {
        lineNumber++;

        if (outerStatus == 0)
        {
            printf("Line %d: not in the format 'ID FirstName LastName'.\n",
                lineNumber);
            problems++;
            continue;
        }

        if (!isValidStudent(&student))
        {
            printf("Line %d: student %d has invalid information.\n",
                lineNumber, student.studentID);
            problems++;
        }

        // Count how many records in the file use this ID
        timesSeen = 0;
        if (fopen_s(&innerPtr, VALIDATION_STUDENT_FILE, "r") == 0 && innerPtr != NULL)
        {
            while ((innerStatus = readRecordLine(innerPtr, &other)) != -1)
            {
                if (innerStatus == 1 && other.studentID == student.studentID)
                {
                    timesSeen++;
                }
            }
            fclose(innerPtr);
        }

        if (timesSeen > 1)
        {
            printf("Line %d: ID %d is used %d times.\n",
                lineNumber, student.studentID, timesSeen);
            problems++;
        }
    }

    fclose(outerPtr);
    return problems;
}
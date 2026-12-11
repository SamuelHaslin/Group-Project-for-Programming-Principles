// validation.c
// Author: Dubem Obinna-Esiowu
// Purpose: Implements the validation rules in validation.h.

#include <stdio.h>
#include <string.h>
#include "validation.h"
#include "studentfile.h"

int isValidName(const char* name)
{
    int length = 0;
    int i = 0;
    char c = 0;

    if (name == NULL)
    {
        return 0;
    }

    length = (int)strlen(name);
    if (length < 1 || length > MAX_NAME_LENGTH)
    {
        return 0;
    }

    for (i = 0; i < length; i++)
    {
        c = name[i];

        // Allowed: capital letter, small letter, hyphen or apostrophe.
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            c == '-' || c == '\''))
        {
            return 0;
        }
    }

    return 1;
}

int isValidStudentId(int id)
{
    return id >= MIN_STUDENT_ID && id <= MAX_STUDENT_ID;
}

int isValidStudent(const struct Student* student)
{
    if (student == NULL)
    {
        return 0;
    }

    return isValidStudentId(student->studentID) &&
        isValidName(student->firstName) &&
        isValidName(student->lastName);
}

int isValidCourseCode(const char* code)
{
    int length = 0;
    int i = 0;
    char c = 0;

    if (code == NULL)
    {
        return 0;
    }

    length = (int)strlen(code);
    if (length < MIN_COURSE_CODE_LENGTH || length > MAX_COURSE_CODE_LENGTH)
    {
        return 0;
    }

    for (i = 0; i < length; i++)
    {
        c = code[i];

        // Allowed: a letter or a digit. Spaces and symbols are rejected.
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9')))
        {
            return 0;
        }
    }

    return 1;
}

void normalizeCourseCode(char* code)
{
    int i = 0;

    if (code == NULL)
    {
        return;
    }

    for (i = 0; code[i] != '\0'; i++)
    {
        // A small letter is 32 higher than its capital ('a' - 'A' is 32),
        // so subtracting 32 turns it into a capital.
        if (code[i] >= 'a' && code[i] <= 'z')
        {
            code[i] = (char)(code[i] - ('a' - 'A'));
        }
    }
}

int validateAllStudents(void)
{
    struct Student list[MAX_STUDENTS];
    int complete = 0;
    int count = 0;
    int problems = 0;
    int i = 0;
    int j = 0;

    count = loadStudents(list, MAX_STUDENTS, &complete);
    if (count < 0)
    {
        printf("Could not open %s.\n", STUDENT_FILE);
        return -1;
    }

    for (i = 0; i < count; i++)
    {
        if (!isValidStudent(&list[i]))
        {
            printf("Record %d (ID %d) has invalid information.\n",
                i + 1, list[i].studentID);
            problems++;
        }

        // Compare this student with every student after it
        // to find duplicate IDs.
        for (j = i + 1; j < count; j++)
        {
            if (list[i].studentID == list[j].studentID)
            {
                printf("Records %d and %d have the same ID (%d).\n",
                    i + 1, j + 1, list[i].studentID);
                problems++;
            }
        }
    }

    if (!complete)
    {
        printf("Record %d could not be read (wrong format, or more than %d students).\n",
            count + 1, MAX_STUDENTS);
        problems++;
    }

    printf("Checked %d student(s): %d problem(s) found.\n", count, problems);
    return problems;
}



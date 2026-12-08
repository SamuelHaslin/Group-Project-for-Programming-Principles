// interactive.c
// Author: Dubem Obinna-Esiowu
// Purpose: Asks the user for input, then calls the search, update and
//          validation functions to do the real work.

#include <stdio.h>
#include "interactive.h"
#include "input.h"
#include "search.h"
#include "update.h"
#include "validation.h"

static void printStudent(const struct Student* student)
{
    printf("ID: %d   Name: %s %s\n",
        student->studentID, student->firstName, student->lastName);
}

void searchStudent(void)
{
    int choice = 0;
    int id = 0;
    char firstName[MAX_NAME_LENGTH + 1];
    char lastName[MAX_NAME_LENGTH + 1];
    struct Student found;
    int result = 0;

    if (!promptInt("Search by 1) ID  2) Name  0) Cancel: ", 0, 2, &choice) || choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        if (!promptInt("Enter student ID: ", MIN_STUDENT_ID, MAX_STUDENT_ID, &id))
        {
            return;
        }
        result = findStudentById(id, &found);
    }
    else
    {
        if (!promptName("Enter first name: ", firstName, (int)sizeof(firstName)) ||
            !promptName("Enter last name: ", lastName, (int)sizeof(lastName)))
        {
            return;
        }
        result = findStudentByName(firstName, lastName, &found);
    }

    if (result)
    {
        printf("Student found:\n");
        printStudent(&found);
    }
    else
    {
        printf("No matching student was found.\n");
    }
}

void updateStudent(void)
{
    int id = 0;
    char firstName[MAX_NAME_LENGTH + 1];
    char lastName[MAX_NAME_LENGTH + 1];
    struct Student current;
    int status = 0;

    if (!promptInt("Enter the ID of the student to update: ",
        MIN_STUDENT_ID, MAX_STUDENT_ID, &id))
    {
        return;
    }

    if (!findStudentById(id, &current))
    {
        printf("No student with ID %d exists.\n", id);
        return;
    }

    printf("Current record:\n");
    printStudent(&current);

    if (!promptName("Enter new first name: ", firstName, (int)sizeof(firstName)) ||
        !promptName("Enter new last name: ", lastName, (int)sizeof(lastName)))
    {
        return;
    }

    status = updateStudentRecord(id, firstName, lastName);

    switch (status)
    {
    case UPDATE_OK:
        printf("Student updated successfully.\n");
        break;
    case UPDATE_NOT_FOUND:
        printf("Update failed: student not found.\n");
        break;
    case UPDATE_INVALID_INPUT:
        printf("Update failed: invalid name.\n");
        break;
    default:
        printf("Update failed: could not access the student file.\n");
        break;
    }
}
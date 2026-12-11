// interactive.c
// Author: Dubem Obinna-Esiowu
// Purpose: Asks the user for input, then calls the search, update and
//          file modules to do the real work.
//
// How every question below works (read it once, the rest repeat it):
//   1. Ask with printf and read with scanf_s.
//   2. scanf_s leaves the Enter key (and any extra typing) waiting, so we
//      read and throw away characters with fgetc until the end of the line.
//      Without this, wrong input such as "abc" would break the next question.
//   3. If scanf_s did not read what we wanted, or the value is not allowed,
//      the loop runs again and asks again.

#include <stdio.h>
#include "interactive.h"
#include "search.h"
#include "update.h"
#include "validation.h"
#include "studentfile.h"
#include "grading.h"

// Defined in grading.c: reads one line of grades.txt (see that file).
int readGradeLine(FILE* ptr, int* id, int* assignCount, float assignGrades[],
    int* testCount, float testGrades[]);

void searchStudent(void)
{
    int choice = 0;
    int id = 0;
    char firstName[MAX_NAME_LENGTH + 1];
    char lastName[MAX_NAME_LENGTH + 1];
    struct Student found;
    int found_it = 0;
    int result = 0;
    int ch = 0;

    // Question 1: how do you want to search?
    while (1)
    {
        printf("Search by 1) ID  2) Name  0) Cancel: ");
        result = scanf_s("%d", &choice);

        ch = fgetc(stdin);
        while (ch != '\n' && ch != EOF)
        {
            ch = fgetc(stdin);
        }

        if (result == EOF)
        {
            return;   // keyboard input ended (Ctrl+Z)
        }
        if (result == 1 && choice >= 0 && choice <= 2)
        {
            break;   // good answer, leave the loop
        }
        printf("Invalid input. Enter 0, 1 or 2.\n");
    }

    if (choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        // Question 2: the student ID.
        while (1)
        {
            printf("Enter student ID: ");
            result = scanf_s("%d", &id);

            ch = fgetc(stdin);
            while (ch != '\n' && ch != EOF)
            {
                ch = fgetc(stdin);
            }

            if (result == EOF)
            {
                return;
            }
            if (result == 1 && isValidStudentId(id))
            {
                break;
            }
            printf("Invalid input. Enter a whole number from %d to %d.\n",
                MIN_STUDENT_ID, MAX_STUDENT_ID);
        }

        found_it = findStudentById(id, &found);
    }
    else
    {
        // Question 2: the first name. %49s reads one word, at most 49 letters.
        while (1)
        {
            printf("Enter first name: ");
            result = scanf_s("%49s", firstName, (unsigned)sizeof(firstName));

            ch = fgetc(stdin);
            while (ch != '\n' && ch != EOF)
            {
                ch = fgetc(stdin);
            }

            if (result == EOF)
            {
                return;
            }
            if (result == 1 && isValidName(firstName))
            {
                break;
            }
            printf("Invalid name. Use letters, hyphens or apostrophes only.\n");
        }

        // Question 3: the last name.
        while (1)
        {
            printf("Enter last name: ");
            result = scanf_s("%49s", lastName, (unsigned)sizeof(lastName));

            ch = fgetc(stdin);
            while (ch != '\n' && ch != EOF)
            {
                ch = fgetc(stdin);
            }

            if (result == EOF)
            {
                return;
            }
            if (result == 1 && isValidName(lastName))
            {
                break;
            }
            printf("Invalid name. Use letters, hyphens or apostrophes only.\n");
        }

        found_it = findStudentByName(firstName, lastName, &found);
    }

    if (found_it)
    {
        printf("Student found:\n");
        printf("ID: %d   Name: %s %s\n", found.studentID, found.firstName, found.lastName);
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
    int result = 0;
    int ch = 0;

    // Question 1: which student?
    while (1)
    {
        printf("Enter the ID of the student to update: ");
        result = scanf_s("%d", &id);

        ch = fgetc(stdin);
        while (ch != '\n' && ch != EOF)
        {
            ch = fgetc(stdin);
        }

        if (result == EOF)
        {
            return;
        }
        if (result == 1 && isValidStudentId(id))
        {
            break;
        }
        printf("Invalid input. Enter a whole number from %d to %d.\n",
            MIN_STUDENT_ID, MAX_STUDENT_ID);
    }

    // Show the current record first, so the user knows what will change.
    if (!findStudentById(id, &current))
    {
        printf("No student with ID %d exists.\n", id);
        return;
    }
    printf("Current record: %s %s\n", current.firstName, current.lastName);

    // Question 2: the new first name.
    while (1)
    {
        printf("Enter new first name: ");
        result = scanf_s("%49s", firstName, (unsigned)sizeof(firstName));

        ch = fgetc(stdin);
        while (ch != '\n' && ch != EOF)
        {
            ch = fgetc(stdin);
        }

        if (result == EOF)
        {
            return;
        }
        if (result == 1 && isValidName(firstName))
        {
            break;
        }
        printf("Invalid name. Use letters, hyphens or apostrophes only.\n");
    }

    // Question 3: the new last name.
    while (1)
    {
        printf("Enter new last name: ");
        result = scanf_s("%49s", lastName, (unsigned)sizeof(lastName));

        ch = fgetc(stdin);
        while (ch != '\n' && ch != EOF)
        {
            ch = fgetc(stdin);
        }

        if (result == EOF)
        {
            return;
        }
        if (result == 1 && isValidName(lastName))
        {
            break;
        }
        printf("Invalid name. Use letters, hyphens or apostrophes only.\n");
    }

    status = updateStudentRecord(id, firstName, lastName);

    if (status == UPDATE_OK)
    {
        printf("Student updated successfully.\n");
    }
    else if (status == UPDATE_NOT_FOUND)
    {
        printf("Update failed: student not found.\n");
    }
    else if (status == UPDATE_INVALID_INPUT)
    {
        printf("Update failed: invalid name.\n");
    }
    else
    {
        printf("Update failed: the student file could not be read or saved.\n");
    }
}

void displayAllStudents(void)
{
    struct Student list[MAX_STUDENTS];
    int complete = 0;
    int count = 0;
    int i = 0;
    int j = 0;

    FILE* gradePtr = NULL;
    int fileID = 0;
    int lineAssignCount = 0;
    int lineTestCount = 0;
    float assignGrades[MAX_GRADES];
    float testGrades[MAX_GRADES];
    int foundGrades = 0;

    count = loadStudents(list, MAX_STUDENTS, &complete);

    if (count < 0)
    {
        printf("Could not open %s.\n", STUDENT_FILE);
        return;
    }

    if (count == 0)
    {
        printf("There are no students yet.\n");
        return;
    }

    printf("%-10s %-20s %-20s\n", "ID", "First name", "Last name");
    for (i = 0; i < count; i++)
    {
        printf("%-10d %-20s %-20s\n",
            list[i].studentID, list[i].firstName, list[i].lastName);

        // Look through grades.txt for lines that belong to this student.
        foundGrades = 0;
        if (fopen_s(&gradePtr, "grades.txt", "r") == 0 && gradePtr != NULL)
        {
            while (readGradeLine(gradePtr, &fileID, &lineAssignCount, assignGrades,
                &lineTestCount, testGrades))
            {
                if (fileID == list[i].studentID)
                {
                    foundGrades = 1;

                    if (lineAssignCount > 0)
                    {
                        printf("    Assignments:");
                        for (j = 0; j < lineAssignCount; j++)
                        {
                            printf(" %.2f", assignGrades[j]);
                        }
                        printf("\n");
                    }
                    if (lineTestCount > 0)
                    {
                        printf("    Tests:      ");
                        for (j = 0; j < lineTestCount; j++)
                        {
                            printf(" %.2f", testGrades[j]);
                        }
                        printf("\n");
                    }
                }
            }
            fclose(gradePtr);
        }

        if (!foundGrades)
        {
            printf("    No grades recorded.\n");
        }
    }
    printf("Total students: %d\n", count);

    if (!complete)
    {
        printf("Warning: some records could not be read. Use the validation option to find them.\n");
    }
}
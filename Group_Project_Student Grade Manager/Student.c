#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "main.h"
#include "student.h"

int studentIDExists(FILE* stdPtr, int searchID)
{
    struct Student student;

    rewind(stdPtr);

    while (fscanf_s(stdPtr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        if (student.studentID == searchID)
        {
            return 1;
        }
    }

    return 0;
}
void addStudent(void)
{
    FILE* stdPtr = NULL;

    errno_t err = fopen_s(&stdPtr, "students.txt", "a+");

    if (err != 0 || stdPtr == NULL)
    {
        printf("Unable to open student file.\n");
        return;
    }

    struct Student student;
    int exists;

    printf("\n===== STUDENT REGISTRATION =====\n");

    // Check for duplicate Student ID
    do
    {
        printf("Enter Student ID: ");
        scanf_s("%d", &student.studentID);

        exists = studentIDExists(stdPtr, student.studentID);

        if (exists)
        {
            printf("This Student ID already exists! Try another ID.\n");
        }

    } while (exists);

    // Collect student information
    printf("Enter First name: ");
    scanf_s("%49s", student.firstName,
        (unsigned)sizeof(student.firstName));

    printf("Enter Last name: ");
    scanf_s("%49s", student.lastName,
        (unsigned)sizeof(student.lastName));

    // Save student information
    fprintf(stdPtr, "%d %s %s\n",
        student.studentID,
        student.firstName,
        student.lastName);

    printf("\nStudent registered successfully!\n");

    fclose(stdPtr);
}


void removeStudent(void)
{
    FILE* stdPtr = NULL;
    FILE* tempPtr = NULL;

    struct Student student;

    int searchID;
    int found;

    do
    {
        found = 0;

        printf("\n===== REMOVE STUDENT =====\n");
        printf("Enter Student ID to remove: ");
        scanf_s("%d", &searchID);

        // Open the original student file
        errno_t err = fopen_s(&stdPtr, "students.txt", "r");

        if (err != 0 || stdPtr == NULL)
        {
            printf("Unable to open student file.\n");
            return;
        }

        // Create temporary file
        err = fopen_s(&tempPtr, "students_temp.txt", "w");

        if (err != 0 || tempPtr == NULL)
        {
            printf("Unable to create temporary file.\n");
            fclose(stdPtr);
            return;
        }

        // Read student records
        while (fscanf_s(stdPtr, "%d %49s %49s",
            &student.studentID,
            student.firstName, (unsigned)sizeof(student.firstName),
            student.lastName, (unsigned)sizeof(student.lastName)) == 3)
        {
            if (student.studentID == searchID)
            {
                found = 1;
                continue;
            }

            // Copy students that are not being deleted
            fprintf(tempPtr, "%d %s %s\n",
                student.studentID,
                student.firstName,
                student.lastName);
        }

        // Close both files
        fclose(stdPtr);
        fclose(tempPtr);

        // Check whether student was found
        if (found == 0)
        {
            printf("Student ID not found. Please try again.\n");
            remove("students_temp.txt");
        }

    } while (found == 0);

    // Replace original file
    if (remove("students.txt") != 0)
    {
        printf("Unable to remove original student file.\n");
        remove("students_temp.txt");
        return;
    }

    if (rename("students_temp.txt", "students.txt") != 0)
    {
        printf("Unable to rename temporary file.\n");
        return;
    }

    printf("\nStudent removed successfully!\n");
}
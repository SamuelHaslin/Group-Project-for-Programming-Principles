#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "main.h"
#include "student.h"


void addStudent(void)
{
    
	FILE* stdPtr = NULL;
	errno_t err = fopen_s(&stdPtr, "students.txt", "a+");

	if ((err != 0) || (stdPtr == NULL))
	{
		printf("Memory Allocation Failed");
		return;
	}
	else
	{
		printf("Student File opened successfully\n");
	}
	

	struct Student student;
    int inputResult;
    do
    {
        printf("\nEnter Student ID (numbers only): ");

        inputResult = scanf_s("%d", &student.studentID);

        //Checks if the input is invalid
        if (inputResult != 1)
        {
            printf("Invalid Student ID! Please enter numbers only.\n");

            // It clears invalid input from the input result storage
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
        //Continues to run until the user enters 
    } while (inputResult != 1);
	
	printf("Enter First name: ");
	scanf_s("%49s", student.firstName, (unsigned)sizeof(student.firstName));

	printf("Enter Last name: ");
	scanf_s("%49s", student.lastName, (unsigned)sizeof(student.lastName));

    int ageResult;

    do
    {
        printf("Enter Student Age: ");

        ageResult = scanf_s("%d", &student.age);

        if (ageResult != 1)
        {
            printf("Invalid age! Please enter numbers only.\n");

            // Clear invalid input from the input value storage
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
        else if (student.age < 1 || student.age > 120)
        {
            printf("Invalid age! Please enter an age between 1 and 120.\n");
            ageResult = 0;
        }

    } while (ageResult != 1);

	fprintf(stdPtr, "%d %s %s %d\n",
		student.studentID,
		student.firstName,
		student.lastName,
		student.age);

	printf("\nStudent registered successfully");

	fclose(stdPtr);
}


void removeStudent(void)
{
    FILE* stdPtr = NULL;
    FILE* tempPtr = NULL;

    struct Student student;

    int searchID;
    int found = 0;
    int inputResult;

    //The part of removing a student
    printf("\n===== REMOVE STUDENT =====\n");

    do
    {
        printf("\nEnter Student ID (0 to cancel): ");

        inputResult = scanf_s("%d", &searchID);

        if (inputResult != 1)
        {
            printf("Invalid Student ID! Enter numbers only.\n");

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        if (searchID < 0)
        {
            printf("Student ID cannot be negative.\n");
            continue;
        }

        if (searchID == 0)
        {
            printf("Student removal cancelled.\n");
            return;
        }

        // Open the existing student file
        errno_t err = fopen_s(&stdPtr, "students.txt", "r");

        if (err != 0 || stdPtr == NULL)
        {
            printf("Unable to open student file.\n");
            return;
        }

        // Creates a temporary file for the student's removal
        err = fopen_s(&tempPtr, "students_temp.txt", "w");

        if (err != 0 || tempPtr == NULL)
        {
            printf("Unable to create temporary file.\n");
            fclose(stdPtr);
            return;
        }

        found = 0;

        // Read student records from the original file
        while (fscanf_s(stdPtr, "%d %49s %49s %d",
            &student.studentID,
            student.firstName, (unsigned)sizeof(student.firstName),
            student.lastName, (unsigned)sizeof(student.lastName),
            &student.age) == 4)
        {
            if (student.studentID == searchID)
            {
                found = 1;
                continue;
            }

            // Copy students that are not being deleted
            fprintf(tempPtr, "%d %s %s %d\n",
                student.studentID,
                student.firstName,
                student.lastName,
                student.age);
        }

        fclose(stdPtr);
        fclose(tempPtr);

        // Check whether the student was found
        if (found == 0)
        {
            printf("Student ID not found.\n");
            remove("students_temp.txt");
        }

    } while (found == 0);

    // Replace the original file
    if (remove("students.txt") != 0)
    {
        printf("Unable to replace the original student file.\n");
        remove("students_temp.txt");
        return;
    }

    //This rename the temporary file with the original student file
    if (rename("students_temp.txt", "students.txt") != 0)
    {
        printf("Unable to rename temporary file.\n");
        printf("Your updated records are in students_temp.txt.\n");
        return;
    }

    //Prints the student that has been deleted successfully
    printf("Student removed successfully!\n");
}

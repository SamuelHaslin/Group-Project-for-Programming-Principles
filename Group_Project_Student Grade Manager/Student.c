#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "main.h"

//Calls the different header file needed into this function
#include "student.h"
#include "validation.h"

//Fucntion of checking if studentID exists
int studentIDExists(FILE* stdPtr, int searchID)
{
    //Creates a struct node for student;
    struct Student student;

    //Moves the file podition to it's starting point
    rewind(stdPtr);

    //Reads all the students information in the file
    while (fscanf_s(stdPtr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        //If the studentID exits
        if (student.studentID == searchID)
        {
            return 1;
        }
    }

    return 0;
}


//Function of the validation of students id registration
int readStudentID(int* studentID)
{
    char input[100];
    int i;
    int number = 0;
    int ch;

    // Reads the Student ID entered by the user
    if (scanf_s("%99s", input, (unsigned)sizeof(input)) != 1)
    {
        return 0;
    }

    // Checks every character entered by the user
    for (i = 0; input[i] != '\0'; i++)
    {
        // Checks if the character is not a digit
        if (input[i] < '0' || input[i] > '9')
        {
            return 0;
        }

        // Converts each digit character into a number
        number = number * 10 + (input[i] - '0');

        // Checks if the number exceeds the permitted range
        if (number > MAX_STUDENT_ID)
        {
            return 0;
        }
    }

    // Checks the minimum Student ID
    if (number < MIN_STUDENT_ID)
    {
        return 0;
    }

    // Checks if extra information was entered after the ID
    ch = getchar();

    if (ch != '\n' && ch != EOF)
    {
        // Clears the remaining input
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }

        return 0;
    }

    // Stores the validated Student ID
    *studentID = number;

    return 1;
}

//Function for adding stdent
void addStudent(void)
{
    //Creates a file pointer
    FILE* stdPtr = NULL;

    //Opens the file and implement error handling
    errno_t err = fopen_s(&stdPtr, "students.txt", "a+");

    //Checks if their is any error or file is not opened successfully
    if (err != 0 || stdPtr == NULL)
    {
        //Prints out when file is not opened
        printf("Unable to open student file.\n");
        return;
    }

    //Creates a new node for the adding of a new student
    struct Student student;
    int exists;

    printf("\n===== STUDENT REGISTRATION =====\n");

    // Check for duplicate Student ID
    do
    {
        //Asks the user to enter student ID
        printf("Enter Student ID: ");

        //Checks if the Student ID entered by the user is valid
        if (!readStudentID(&student.studentID))
        {
            //Prints when an invalid ID is entered
            printf("Invalid Student ID! Enter numbers only (1 - 9999999).\n");
            //Takes it down to the while look
            exists = 1;

            //Jumps the invalid entry of the user
            continue;
        }

        //Checks if the student ID already exists
        exists = studentIDExists(stdPtr, student.studentID);

        if (exists)
        {
            //Prints if the ID already exists
            printf("This Student ID already exists! Try another ID.\n");
        }

        //Continues to ask the user to re-enter the ID until a valid one is entered
    } while (exists);

    // Collect student first and last name
    printf("Enter First name: ");

    //Stores the first name of the student
    scanf_s("%49s", student.firstName,
        (unsigned)sizeof(student.firstName));

    printf("Enter Last name: ");

    //Stores the last name of the student
    scanf_s("%49s", student.lastName,
        (unsigned)sizeof(student.lastName));

    // prints the student information into the file
    fprintf(stdPtr, "%d %s %s\n",
        student.studentID,
        student.firstName,
        student.lastName);

    //Message for verifying that the student is registered successfully
    printf("\nStudent registered successfully!\n");

    //Closes the file
    fclose(stdPtr);
}


//Function of the removing of a student
void removeStudent(void)
{
    //Creates a pointer to the file
    FILE* stdPtr = NULL;

    //Creates a temporary pointer to the file
    FILE* tempPtr = NULL;

    //Creates a node for the student information
    struct Student student;

    //Variable for the operation
    int options;
    int searchID;
    int found;

    //Continues until id is found
    do
    {
        found = 0;

        //Header message for the user
        printf("\n===== REMOVE STUDENT =====\n");

        //Options given to the user
        printf("1.Enter ID\n2.Cancel\n");
        printf("Enter your choice: ");

        //Checks if the number entered is an integer
        if (scanf_s("%d", &options) != 1)
        {
            //Message for when the option entered is not an integer
            printf("Invalid input! Enter numbers only\n");
            while (getchar() != '\n');
            continue;
        }

        //Checks if the user enters a different number from the options
        if (options < 1 || options > 2)
        {
            printf("You should choose from 1 to 2 in the options\n");

            //Continue to ask the user again to choose a valid option
            continue;
        }

        //User enters the option to cancelling the removal of a student
        if (options == 2)
        {
            printf("Student removal cancelled\n");
            return;
        }

        //User selects to enter the student ID
        if (options == 1)
        {
            //Continues asking until a valid student ID is entered
            do
            {
                //Asks the user to enter the student ID
                printf("Enter the Id of the student to remove: ");

                //Checks if the ID entered by the user is valid
                if (!readStudentID(&searchID) )
                {
                    //Prints when an invalid ID is entered
                    printf("Invalid Student ID! Enter Positive integers only.\n");
                }
                
                //Continues until a valid id is entered
            } while (!isValidStudentId(searchID));
        }

        //Opens the original student file in read mode
        errno_t err = fopen_s(&stdPtr, "students.txt", "r");

        //Checks if there is any error or file not opened successfully
        if (err != 0 || stdPtr == NULL)
        {
            printf("Unable to open student file.\n");
            return;
        }

        //Opens the student temporary file
        err = fopen_s(&tempPtr, "students_temp.txt", "w");

        //Checks if opened successfully without any error
        if (err != 0 || tempPtr == NULL)
        {
            printf("Unable to create temporary file.\n");

            //Closes file if not opened successfully
            fclose(stdPtr);
            return;
        }

        //Reads all student records
        while (fscanf_s(stdPtr, "%d %49s %49s",
            &student.studentID,
            student.firstName, (unsigned)sizeof(student.firstName),
            student.lastName, (unsigned)sizeof(student.lastName)) == 3)
        {
            //Checks if student ID exists
            if (student.studentID == searchID)
            {
                //Confirms that the student ID is found
                found = 1;

                //Skips the student that has been found
                continue;
            }

            //Copies students that are not skipped into the temporary file
            fprintf(tempPtr, "%d %s %s\n",
                student.studentID,
                student.firstName,
                student.lastName);
        }

        //Closes the temporary and original file
        fclose(stdPtr);
        fclose(tempPtr);

        //If student was not found
        if (found == 0)
        {
            //Telling the user that student is not found
            printf("Student ID not found. Please try again.\n");
        }

        //Takes the function to ask the user to re-enter the ID again
    } while (found == 0);


    //Opens the temporary file for reading
    errno_t err = fopen_s(&tempPtr, "students_temp.txt", "r");

    //Checks if the temporary file opened successfully
    if (err != 0 || tempPtr == NULL)
    {
        printf("Unable to open temporary file.\n");
        return;
    }

    //Opens the original student file in writing mode
    err = fopen_s(&stdPtr, "students.txt", "w");

    //Checks if the original file opened successfully
    if (err != 0 || stdPtr == NULL)
    {
        printf("Unable to open original student file.\n");

        //Closes the temporary file
        fclose(tempPtr);
        return;
    }

    //Reads the updated student records from the temporary file
    while (fscanf_s(tempPtr, "%d %49s %49s",
        &student.studentID,
        student.firstName, (unsigned)sizeof(student.firstName),
        student.lastName, (unsigned)sizeof(student.lastName)) == 3)
    {
        //Writes the updated student records into the original file
        fprintf(stdPtr, "%d %s %s\n",
            student.studentID,
            student.firstName,
            student.lastName);
    }

    //Closes both files
    fclose(tempPtr);
    fclose(stdPtr);

    //Message to tell the user that the student is removed
    printf("\nStudent %d removed successfully!\n", searchID);
}
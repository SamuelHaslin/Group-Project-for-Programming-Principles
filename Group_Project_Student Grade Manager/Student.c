#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "main.h"

//Calls the different header file needed into this function
#include "student.h"
#include "validation.h"
#include "input.h"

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

//Function of adding stdent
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
        //Checks if the user enters an integer or a character
        if(scanf_s("%d", &student.studentID) != 1)
        {
            //prints when a character is entered
            printf("Invalid input! Characters are not allowed. Please enter numbers only\n");
            while (getchar() != '\n');
            exists = 1;
            //Clears what entered by the user and wipes off the invalid input
            continue;
        }
        
        //Check if the id entered is in the range of 1 - 9999999
        if (student.studentID < MIN_ID_LENGTH || student.studentID > MAX_ID_LENGTH)
        {
            //Prints when the id is not in the accepted range
            printf("Student Id should range from (1 - 9999999)\n");
            exists = 1;
            //Clears what entered by the user and ask the user to re-enter the id again
            continue;
        }
        
        //Checks if the student ID already exists
        exists = studentIDExists(stdPtr, student.studentID);

        if (exists)
        {
            //Prints if the ID already exists
            printf("This Student ID already exists! Try another ID.\n");
        }
        //Contune to ask the user to re-enter the id, until a valid one is entered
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
            printf("Invalid input! Enter numbers only");
            while (getchar() != '\n');
            continue;
        }

        //Chcks if the user enters a different number from the options
        if (options  < 1 || options > 2)
        {
            printf("You should choose from 1 to 2 in the options");
            //Continue to ask the user again to choose a valid option
            continue;
        }

        //User enters the option to cancelling the removal of a student
        if (options == 2)
        {
            printf("Student removal cancelled");
            return;
        }

        //User selects to enter the student ID
        if (options == 1)
        {
            //Asks the user to enter the student ID
            printf("Enter the Id of the student to remove: ");

            //Checks if the id entered by the user is an integer
            if (scanf_s("%d", &searchID) != 1)
            {
                //Prints when a integer is not entered
                printf("Invalid input! Enter integers only.");
                //Checks all the characters
                while (getchar() != '\n');
                //Removes whats entered by the user, and asks the user to re-enter the id
                continue;
            }
            
            //Checks if the id entered is at the correct range
            if (searchID < MIN_ID_LENGTH || searchID > MAX_ID_LENGTH)
            {
                //Message to tell the user about the range it should be
                printf("Student Id should range from (1 - 9999999)");
                continue;
            }
        }
        // Opens the original student file in read mood
        errno_t err = fopen_s(&stdPtr, "students.txt", "r");

        //Checks if their is any error or file not opened successfully
        if (err != 0 || stdPtr == NULL)
        {
            printf("Unable to open student file.\n");
            return;
        }

        // Opens the student temporary file
        err = fopen_s(&tempPtr, "students_temp.txt", "w");

        //Chcks if opened successfull without any error
        if (err != 0 || tempPtr == NULL)
        {
            printf("Unable to create temporary file.\n");
            //Closes file if not opened sucessfully
            fclose(stdPtr);
            return;
        }

        // Reads all student records
        while (fscanf_s(stdPtr, "%d %49s %49s",
            &student.studentID,
            student.firstName, (unsigned)sizeof(student.firstName),
            student.lastName, (unsigned)sizeof(student.lastName)) == 3)
        {
            //Checks if student Id exists
            if (student.studentID == searchID)
            {
                //Confirms that the student id is found
                found = 1;
                //Skips the student that has been found
                continue;
            }

            // Copy students that are not skipped in the file
            fprintf(tempPtr, "%d %s %s\n",
                student.studentID,
                student.firstName,
                student.lastName);
        }

        // Closes the temporary and original file
        fclose(stdPtr);
        fclose(tempPtr);

        //If student was not found
        if (found == 0)
        {
            //Telling the user that student is not found
            printf("Student ID not found. Please try again.\n");
            //Deletes the temporary file created
            remove("students_temp.txt");
        }
        
      //Takes the funtion to aks the user to reenter the id again
    } while (found == 0);

    //Checks if the original student file can be removed
    if (remove("students.txt") != 0)
    {
        //Telling user that file cannot be removed
        printf("Unable to remove original student file.\n");
        //deletes the temporary file created
        remove("students_temp.txt");
        return;
    }

    //If original file is removed
    //The temporary file will remain active, and it will be renamed to the original file that has been deleted
    if (rename("students_temp.txt", "students.txt") != 0)
    {
        //Prints if the file is not renamed
        printf("Unable to rename temporary file.\n");
        return;
    }

    //Message to tell the user the student is removed
    printf("\nStudent %d removed successfully!\n", searchID);
}
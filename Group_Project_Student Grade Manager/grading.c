#include<stdio.h>
#include<stdlib.h> 
#include "grading.h"
#include "Student.h"
#include"search.h"
#include "validation.h"

// Checks whether a grade is within the accepted range
int isValidGrade(float grade)
{
	if (grade >= 0 && grade <= 100)
	{
		return 1;
	}

	return 0;
}

// Calculates the average of student grades
float calculateAverage(float total, int count)
{
	if (count <= 0)
	{
		return -1.0f;
	}

	return total / count;
}

//Check if the user entered a valid input on a single line 
int lineCheck(int result, char next)
{
	//Checks if the end of the input has been reached 
	if (result == EOF)
	{
		return EOF;
	}
	/*Checks if two values were successfully read.*/
	if (result == 2 && next == '\n')
	{
		return 1;
	}

	/*Clear any remaining character on the input line and
	clear invalid input so it doesn't affect the next scanf*/
	scanf_s("%*[^\n]");
	scanf_s("%*c");

	return 0;
}


//checks if students exists in students.txt 
int studentExists(int searchID)
{
	FILE* studentPtr = NULL;
	struct Student student;

	errno_t err = fopen_s(&studentPtr, "students.txt", "r");

	if (err != 0 || studentPtr == NULL)
	{
		printf("Unable to open students.txt. \n");
		return 1;
	}

	while (fscanf_s(studentPtr, "%d %49s %49s",
		&student.studentID,
		student.firstName, (unsigned)sizeof(student.firstName),
		student.lastName, (unsigned)sizeof(student.lastName)) == 3)
	{
		if (student.studentID == searchID)
		{
			fclose(studentPtr);
			return 1;
		}
	}

	fclose(studentPtr);
	return 0;
}

int EnterGrades()
{
	//Variable declaration 
	int studentID;
	float temp;
	int option;
	int gradeCount;
	int validInput;
	int result;
	char next;

	//Initialize all assigment and test grades to 0 to start. 
	struct grades studentGrades = { 0 };

	//Asks for user to enter a student ID 
	printf("\n Enter Student ID: ");

	//Infinite loop that continues asking the user to enter a valid student ID until they do. 
	while (1)
	{
		/*Read the student ID and next character. %c is used to check if the user pressed enter. HOW?*/
		result = scanf_s("%d%c", &studentID, &next, 1);

		//Checks if the input is valid 
		validInput = lineCheck(result, next);

		//Exits if there is no more input 
		if (validInput == EOF)
		{
			return 0;
		}

		//Continue if the user entered a valid integer on one line 
		if (validInput == 1)
		{
			//Check if the student ID exists in students.txt
			if (studentExists(studentID))
			{
				break;
			}

			printf("student ID not found. Please enter another student ID: ");
		}
		else
		{
			printf("Invalid Student ID. Please enter a valid ID: ");
		}
	}

	do
	{
		//Display grade menu 
		printf("\nGrade option menu: \n");
		printf("1. Assignment grades\n");
		printf("2. Test grades\n");
		printf("3. Cancel\n");
		printf("Please enter an option: ");

		//Infinite loop that keeps asking the user for a menu option until they enter a valid choice. 
		while (1)
		{
			//Read input from user and check if the input is valid 
			result = scanf_s("%d%c", &option, &next, 1);
			validInput = lineCheck(result, next);

			//Exit if there is no more input 
			if (validInput == EOF)
			{
				return 0;
			}

			//Checks if the entered option is a valid integer from 1 to 3 
			if (validInput == 1 && option >= 1 && option <= 3)
			{
				break;
			}
			printf("Invalid option. Please enter an option between 1 and 3: ");
		}


		switch (option)
		{
		case 1:
			//Ask how many assigments the user wants to ente r
			printf("You can enter up to 20 grades at time.\n");
			printf("Enter the amount of grades you would like to enter:\n");

			/*Check if the input for the number of assignment grades the user wants to
			enter is valid.*/
			while (1)
			{
				result = scanf_s("%d%c", &gradeCount, &next, 1);
				validInput = lineCheck(result, next);

				if (validInput == EOF)
				{
					return 0;
				}

				//Checks if grade count is between 1 and 20
				if (validInput == 1 && gradeCount >= 1 && gradeCount <= 20)
				{
					break;
				}

				printf("Invalid amount. Please enter a number between 1 and 20: ");
			}

			//Asks the user to enter the assignment grades 
			printf("Please enter your students grades below: \n");

			//Asks the user to enter the requested number of assignment grades 
			for (int i = 0; i < gradeCount; i++)
			{
				printf("Assignment %d grade (-1 to cancel): ", i + 1);

				//Checks if the assignment grade entered is valid 
				while (1)
				{
					result = scanf_s("%f%c", &temp, &next, 1);
					validInput = lineCheck(result, next);

					if (validInput == EOF)
					{
						return 0;
					}

					if (validInput == 1)
					{
						//Exits if the user enter -1 and cancels the grade entry 
						if (temp == -1)
						{
							printf("Grade entry cancelled.\n");
							return 0;
						}

						//Checks if the input is between 0 and 100 
						if (isValidGrade(temp))
						{
							break;
						}
					}

					printf("Invalid grade. Please enter a grade between 0 and 100: ");
				}

				//Stores the valid assignment grades in the array 
				studentGrades.assignGrades[i] = temp;
			}

			//Stores the total number of assignment grades entered 
			studentGrades.assignCount = gradeCount;
			break;


		case 2:
			//Asks how many grades the user wants to enter 
			printf("You can only enter upto 20 grades at time.\n");
			printf("Enter the amount of grades you would like to enter:\n");

			//Infinite loop to validate the number of test grades until the user enters the correct one. 
			while (1)
			{
				result = scanf_s("%d%c", &gradeCount, &next, 1);
				validInput = lineCheck(result, next);

				if (validInput == EOF)
				{
					return 0;
				}
				//Cechk if the input is between 1 and 20
				if (validInput == 1 && gradeCount >= 1 && gradeCount <= 20)
				{
					break;
				}

				printf("Invalid amount. Please enter a number between 1 and 20: ");
			}

			//Asks the user to enter the test grades 
			printf("Please enter your students grades below: \n");

			for (int i = 0; i < gradeCount; i++)
			{
				printf("Test %d grade (-1 to cancel): ", i + 1);

				//Infinite loop to valide the test grades entered by the user 
				while (1)
				{
					//Read grade from user and check if the input is valid
					result = scanf_s("%f%c", &temp, &next, 1);
					validInput = lineCheck(result, next);

					if (validInput == EOF)
					{
						return 0;
					}

					//check if the input is valid 
					if (validInput == 1)
					{
						//Cancels grade entry if the user enter -1 
						if (temp == -1)
						{
							printf("Grade entry cancelled.\n");
							return 0;
						}

						//checks if the valid input is between 0 and 100 
						if (isValidGrade(temp))
						{
							break;
						}
					}

					printf("Invalid grade. Please enter a grade between 0 and 100: ");
				}

				//Adds the valid test grade to the array 
				studentGrades.testGrades[i] = temp;
			}

			//Stores the total number of test grades entered 
			studentGrades.testCount = gradeCount;
			break;
		case 3:
			//Cancel the grade-entry process and return to main menu 
			printf("Grade entry cancelled.\n");
			return 0;
		default:

			//Prints an error to the screen if an invalid menu option is selected 
			printf("Invalid option. Please select an option between 1 and 3.\n");
			break;
		}
	} while (option < 1 || option > 3);

	//Appends newly added grades to the grade file 
	FILE* gradePtr;
	errno_t err = fopen_s(&gradePtr, "grades.txt", "a");

	//Checks if the file was opened successfully 
	if ((err != 0) || gradePtr == NULL)
	{
		printf("unable to open grades.txt.\n");
		return 1;
	}
	else
		printf("File opened successfully\n");

	//save student ID and the number of assignment grades 
	fprintf(gradePtr, " %d %d", studentID,
		studentGrades.assignCount);

	for (int i = 0; i < studentGrades.assignCount; i++)
	{
		fprintf(gradePtr, " %.2f", studentGrades.assignGrades[i]);
	}

	//Save assigment grades to the file 
	fprintf(gradePtr, " %d %d", studentID,
		studentGrades.testCount);

	//Save each test grade to the file 
	for (int i = 0; i < studentGrades.testCount; i++)
	{
		fprintf(gradePtr, " %.2f", studentGrades.testGrades[i]);
	}

	//Move to a new line after daving the grades 
	fprintf(gradePtr, "\n");

	//Close the file after writing the grades to the file 
	fclose(gradePtr);

	//Print to the screen that the grades have been recorded. 
	printf("Grades recorded successfully!\n");

	return 0;
}

// Reads one line of grades.txt. A line looks like this:
// ID assignCount grades... ID testCount grades...
// Returns 1 if the line was read, 0 at the end of the file or on a bad line.
int readGradeLine(FILE* ptr, int* id, int* assignCount, float assignGrades[],
	int* testCount, float testGrades[])
{
	int i;
	int secondID;

	if (fscanf_s(ptr, "%d %d", id, assignCount) != 2)
	{
		return 0;
	}
	if (*assignCount < 0 || *assignCount > MAX_GRADES)
	{
		return 0;
	}
	for (i = 0; i < *assignCount; i++)
	{
		if (fscanf_s(ptr, "%f", &assignGrades[i]) != 1)
		{
			return 0;
		}
	}

	if (fscanf_s(ptr, "%d %d", &secondID, testCount) != 2)
	{
		return 0;
	}
	if (*testCount < 0 || *testCount > MAX_GRADES)
	{
		return 0;
	}
	for (i = 0; i < *testCount; i++)
	{
		if (fscanf_s(ptr, "%f", &testGrades[i]) != 1)
		{
			return 0;
		}
	}
	return 1;
}

// Writes one line in the same format that readGradeLine reads.
void writeGradeLine(FILE* ptr, int id, int assignCount, float assignGrades[],
	int testCount, float testGrades[])
{
	int i;

	fprintf(ptr, "%d %d", id, assignCount);
	for (i = 0; i < assignCount; i++)
	{
		fprintf(ptr, " %.2f", assignGrades[i]);
	}
	fprintf(ptr, " %d %d", id, testCount);
	for (i = 0; i < testCount; i++)
	{
		fprintf(ptr, " %.2f", testGrades[i]);
	}
	fprintf(ptr, "\n");
}

//Done by Sarah
// Menu option 5
void showStudentAverage(void)
{
	FILE* gradePtr = NULL;
	struct Student student;
	int studentID;
	int fileID;
	int lineAssignCount;
	int lineTestCount;
	float assignGrades[MAX_GRADES];
	float testGrades[MAX_GRADES];
	int i;
	float assignSum = 0.0f;
	int assignCount = 0;
	float testSum = 0.0f;
	int testCount = 0;
	int result = 0;
	int ch = 0;

	// Ask for the student ID
	while (1)
	{
		printf("Enter student ID: ");
		result = scanf_s("%d", &studentID);

		ch = fgetc(stdin);
		while (ch != '\n' && ch != EOF)
		{
			ch = fgetc(stdin);
		}

		if (result == EOF)
		{
			return;
		}
		if (result == 1 && isValidStudentId(studentID))
		{
			break;
		}
		printf("Invalid input. Enter a whole number from %d to %d.\n",
			MIN_STUDENT_ID, MAX_STUDENT_ID);
	}

	if (!findStudentById(studentID, &student))
	{
		printf("No student with ID %d exists.\n", studentID);
		return;
	}

	if (fopen_s(&gradePtr, "grades.txt", "r") != 0 || gradePtr == NULL)
	{
		printf("No grades have been recorded yet.\n");
		return;
	}

	while (readGradeLine(gradePtr, &fileID, &lineAssignCount, assignGrades,
		&lineTestCount, testGrades))
	{
		if (fileID == studentID)
		{
			for (i = 0; i < lineAssignCount; i++)
			{
				assignSum = assignSum + assignGrades[i];
				assignCount++;
			}
			for (i = 0; i < lineTestCount; i++)
			{
				testSum = testSum + testGrades[i];
				testCount++;
			}
		}
	}
	fclose(gradePtr);

	if (assignCount + testCount == 0)
	{
		printf("No grades recorded for %s %s.\n", student.firstName, student.lastName);
		return;
	}

	printf("\nAverages for %s %s (ID %d)\n", student.firstName, student.lastName, studentID);

	if (assignCount > 0)
	{
		printf("Assignment average: %.2f (%d grades)\n",
			calculateAverage(assignSum, assignCount), assignCount);
	}
	else
	{
		printf("No assignment grades recorded.\n");
	}

	if (testCount > 0)
	{
		printf("Test average: %.2f (%d grades)\n",
			calculateAverage(testSum, testCount), testCount);
	}
	else
	{
		printf("No test grades recorded.\n");
	}

	printf("Overall average: %.2f\n",
		calculateAverage(assignSum + testSum, assignCount + testCount));
}

//done by Sarah
// Menu option 8
void updateStudentGrade(void)
{
	FILE* inPtr = NULL;
	FILE* tempPtr = NULL;
	struct Student student;
	int studentID;
	int type;
	int number;
	int gradeNumber;
	float newGrade;
	int fileID;
	int lineAssignCount;
	int lineTestCount;
	float assignGrades[MAX_GRADES];
	float testGrades[MAX_GRADES];
	int i;
	int result = 0;
	int ch = 0;

	// Ask for the student ID
	while (1)
	{
		printf("Enter student ID: ");
		result = scanf_s("%d", &studentID);

		ch = fgetc(stdin);
		while (ch != '\n' && ch != EOF)
		{
			ch = fgetc(stdin);
		}

		if (result == EOF)
		{
			return;
		}
		if (result == 1 && isValidStudentId(studentID))
		{
			break;
		}
		printf("Invalid input. Enter a whole number from %d to %d.\n",
			MIN_STUDENT_ID, MAX_STUDENT_ID);
	}

	if (!findStudentById(studentID, &student))
	{
		printf("No student with ID %d exists.\n", studentID);
		return;
	}

	// Ask which kind of grade to update
	while (1)
	{
		printf("Update 1) Assignment grade  2) Test grade: ");
		result = scanf_s("%d", &type);

		ch = fgetc(stdin);
		while (ch != '\n' && ch != EOF)
		{
			ch = fgetc(stdin);
		}

		if (result == EOF)
		{
			return;
		}
		if (result == 1 && (type == 1 || type == 2))
		{
			break;
		}
		printf("Invalid input. Enter 1 or 2.\n");
	}

	if (fopen_s(&inPtr, "grades.txt", "r") != 0 || inPtr == NULL)
	{
		printf("No grades have been recorded yet.\n");
		return;
	}

	// First pass: show this student's grades with numbers
	number = 0;
	while (readGradeLine(inPtr, &fileID, &lineAssignCount, assignGrades,
		&lineTestCount, testGrades))
	{
		if (fileID == studentID)
		{
			if (type == 1)
			{
				for (i = 0; i < lineAssignCount; i++)
				{
					number++;
					printf("%d. %.2f\n", number, assignGrades[i]);
				}
			}
			else
			{
				for (i = 0; i < lineTestCount; i++)
				{
					number++;
					printf("%d. %.2f\n", number, testGrades[i]);
				}
			}
		}
	}
	fclose(inPtr);

	if (number == 0)
	{
		printf("No grades of that type recorded for this student.\n");
		return;
	}

	// Ask which grade to change (1 to number)
	while (1)
	{
		printf("Enter the number of the grade to change: ");
		result = scanf_s("%d", &gradeNumber);

		ch = fgetc(stdin);
		while (ch != '\n' && ch != EOF)
		{
			ch = fgetc(stdin);
		}

		if (result == EOF)
		{
			return;
		}
		if (result == 1 && gradeNumber >= 1 && gradeNumber <= number)
		{
			break;
		}
		printf("Invalid input. Enter a whole number from 1 to %d.\n", number);
	}

	// Ask for the new grade (a decimal number, so %f and a float)
	while (1)
	{
		printf("Enter the new grade (0 to 100): ");
		result = scanf_s("%f", &newGrade);

		ch = fgetc(stdin);
		while (ch != '\n' && ch != EOF)
		{
			ch = fgetc(stdin);
		}

		if (result == EOF)
		{
			return;
		}
		if (result == 1 && newGrade >= 0 && newGrade <= 100)
		{
			break;
		}
		printf("Invalid input. Enter a number from 0 to 100.\n");
	}

	// Second pass: copy every line to a temp file, changing one grade
	if (fopen_s(&inPtr, "grades.txt", "r") != 0 || inPtr == NULL)
	{
		printf("Unable to open grades.txt.\n");
		return;
	}
	if (fopen_s(&tempPtr, "grades_temp.txt", "w") != 0 || tempPtr == NULL)
	{
		printf("Unable to create temporary file.\n");
		fclose(inPtr);
		return;
	}

	number = 0;
	while (readGradeLine(inPtr, &fileID, &lineAssignCount, assignGrades,
		&lineTestCount, testGrades))
	{
		if (fileID == studentID)
		{
			if (type == 1)
			{
				for (i = 0; i < lineAssignCount; i++)
				{
					number++;
					if (number == gradeNumber)
					{
						assignGrades[i] = newGrade;
					}
				}
			}
			else
			{
				for (i = 0; i < lineTestCount; i++)
				{
					number++;
					if (number == gradeNumber)
					{
						testGrades[i] = newGrade;
					}
				}
			}
		}
		writeGradeLine(tempPtr, fileID, lineAssignCount, assignGrades,
			lineTestCount, testGrades);
	}
	fclose(inPtr);
	fclose(tempPtr);

	if (remove("grades.txt") != 0)
	{
		printf("Unable to replace grades.txt.\n");
		remove("grades_temp.txt");
		return;
	}
	if (rename("grades_temp.txt", "grades.txt") != 0)
	{
		printf("Unable to rename temporary file.\n");
		return;
	}

	printf("Grade updated successfully.\n");
}

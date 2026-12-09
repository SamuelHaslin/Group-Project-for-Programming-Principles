#include<stdio.h>
#include<stdlib.h> 
#include "grading.h"
#include "Student.h"
#include "input.h"
#include"search.h"
#include "validation.h"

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
	int studentID; 
	int temp; 
	int option;
	int gradeCount; 

	struct grades studentGrades = { 0 }; 

	//Ask for student's ID 
	printf("\n Enter Student ID: "); 

	if (scanf_s("%d", &studentID) != 1)
	{
		printf("Invalid Student ID.\n"); 

		int ch; 
		while ((ch = getchar()) != '\n' && ch != EOF)
		{
		}

		return 1; 
	}

	//Check if the student exists 
	if (!studentExists(studentID))
	{
		printf("Studnet ID not found.\n"); 
		return 1; 
	}

	//Display grade menu 
	printf("\nGrade option menu: \n");
	printf("1. Assignment grades\n");
	printf("2. Test grades\n"); 
	printf("3. Exit\n"); 
	printf("Would you like to enter a grade for a student assignment or test?\nPlease enter an option: "); 
	scanf_s("%d", &option); 
	
	switch (option)
	{
	case 1:
		
		printf("You can enter up to 20 grades at time.\n"); 
		printf("Enter the amount of grades you would like to enter:\n");
		scanf_s("%d", &gradeCount); 
		
		//Recieve and store student grades 
		printf("Please enter your students grades below: ");

		for (int i = 0; i < gradeCount; i++)
		{
			printf("\nAssignment %d grade: ", i + 1);
			scanf_s("%d", &temp);

			studentGrades.assignGrades[i] = temp;

		}

		studentGrades.assignCount = gradeCount; 
		break; 

	case 2:
		printf("You can only enter upto 20 grades at time.\n");
		printf("Enter the amount of grades you would like to enter:\n");
		scanf_s("%d", &gradeCount);

		//Recieve and store student grades 
		printf("Please enter your students grades below: ");

		for (int i = 0; i < gradeCount; i++)
		{
			printf("\nTest %d grade: ", i + 1);
			scanf_s("%d", &temp);

			studentGrades.testGrades[i] = temp;
		}

		studentGrades.testCount = gradeCount; 
		break; 

	case 3: 
		break; 
	}

	//Enter result into student file
	FILE* gradePtr; 
	errno_t err = fopen_s(&gradePtr, "grades.txt", "a"); 

	if ((err != 0) || gradePtr == NULL)
	{
		printf("unable to open grades.txt.\n");
		return 1;
	}
	else
		printf("File opened successfully\n"); 

	//save student ID and assignment grades 
	fprintf(gradePtr, " %d %d", studentID, 
		studentGrades.assignCount);

	for (int i = 0; i < studentGrades.assignCount; i++)
	{
		fprintf(gradePtr, " %d", studentGrades.assignGrades[i]); 
	}

	//Save student ID and assignment grades 
	fprintf(gradePtr, " %d %d", studentID,
		studentGrades.testCount);

	for (int i = 0; i < studentGrades.testCount; i++)
	{
		fprintf(gradePtr, " %d", studentGrades.testGrades[i]); 
	}

	fprintf(gradePtr, "\n"); 

	fclose(gradePtr);

	printf("Grades recorded successfully!\n");

	return 0; 
}

//Add proper invalid input check 

// Reads one line of grades.txt. A line looks like this:
// ID assignCount grades... ID testCount grades...
// Returns 1 if the line was read, 0 at the end of the file or on a bad line.
int readGradeLine(FILE* ptr, int* id, int* assignCount, int assignGrades[],
	int* testCount, int testGrades[])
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
		if (fscanf_s(ptr, "%d", &assignGrades[i]) != 1)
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
		if (fscanf_s(ptr, "%d", &testGrades[i]) != 1)
		{
			return 0;
		}
	}
	return 1;
}

// Writes one line in the same format that readGradeLine reads.
void writeGradeLine(FILE* ptr, int id, int assignCount, int assignGrades[],
	int testCount, int testGrades[])
{
	int i;

	fprintf(ptr, "%d %d", id, assignCount);
	for (i = 0; i < assignCount; i++)
	{
		fprintf(ptr, " %d", assignGrades[i]);
	}
	fprintf(ptr, " %d %d", id, testCount);
	for (i = 0; i < testCount; i++)
	{
		fprintf(ptr, " %d", testGrades[i]);
	}
	fprintf(ptr, "\n");
}

// Menu option 5
void showStudentAverage(void)
{
	FILE* gradePtr = NULL;
	struct Student student;
	int studentID;
	int fileID;
	int lineAssignCount;
	int lineTestCount;
	int assignGrades[MAX_GRADES];
	int testGrades[MAX_GRADES];
	int i;
	int assignSum = 0;
	int assignCount = 0;
	int testSum = 0;
	int testCount = 0;

	if (!promptInt("Enter student ID: ", MIN_STUDENT_ID, MAX_STUDENT_ID, &studentID))
	{
		return;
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
			(float)assignSum / assignCount, assignCount);
	}
	else
	{
		printf("No assignment grades recorded.\n");
	}

	if (testCount > 0)
	{
		printf("Test average: %.2f (%d grades)\n",
			(float)testSum / testCount, testCount);
	}
	else
	{
		printf("No test grades recorded.\n");
	}

	printf("Overall average: %.2f\n",
		(float)(assignSum + testSum) / (assignCount + testCount));
}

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
	int newGrade;
	int fileID;
	int lineAssignCount;
	int lineTestCount;
	int assignGrades[MAX_GRADES];
	int testGrades[MAX_GRADES];
	int i;

	if (!promptInt("Enter student ID: ", MIN_STUDENT_ID, MAX_STUDENT_ID, &studentID))
	{
		return;
	}

	if (!findStudentById(studentID, &student))
	{
		printf("No student with ID %d exists.\n", studentID);
		return;
	}

	if (!promptInt("Update 1) Assignment grade  2) Test grade: ", 1, 2, &type))
	{
		return;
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
					printf("%d. %d\n", number, assignGrades[i]);
				}
			}
			else
			{
				for (i = 0; i < lineTestCount; i++)
				{
					number++;
					printf("%d. %d\n", number, testGrades[i]);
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

	if (!promptInt("Enter the number of the grade to change: ", 1, number, &gradeNumber))
	{
		return;
	}
	if (!promptInt("Enter the new grade (0 to 100): ", 0, 100, &newGrade))
	{
		return;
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
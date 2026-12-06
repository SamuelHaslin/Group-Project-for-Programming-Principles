#include<stdio.h>
#include<stdlib.h> 
#include "grading.h"
#include "Student.h"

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
	fprintf(gradePtr, "%d %d", studentID, 
		studentGrades.assignCount);

	for (int i = 0; i < studentGrades.assignCount; i++)
	{
		fprintf(gradePtr, " %d", studentGrades.assignGrades[i]); 
	}

	//Save student ID and assignment grades 
	fprintf(gradePtr, "%d %d", studentID,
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
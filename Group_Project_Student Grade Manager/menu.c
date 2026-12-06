#include<stdio.h>
#include"main.h"
void displayMenu(void)
{
	printf("\n==============STUDENT GRADE MANAGER ===================\n");
	printf("1.Add a New Student\n");
	printf("2.Remove a Student\n");
	printf("3.Search for a Student\n");
	printf("4.Record Student Grades\n");
	printf("5.Calculates Student Average\n");
	printf("6.Display All Students and Grades\n");
	printf("7.Update Student Information\n");
	printf("8.exit\n");
}

int getMenuChoice(void)
{
	int choice;
	printf("Enter your choice : ");
	if (scanf_s("%d", &choice) != 1)
	{
		printf("invalid input, please enter numbers only");
		return 0;
	}
	if (choice < 1 || choice > 8)
	{
		printf("Invalid choice, please select a number from 1 to 8\n");
		return 0;
	}
	return choice;
}
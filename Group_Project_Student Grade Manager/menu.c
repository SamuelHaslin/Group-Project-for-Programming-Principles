#include<stdio.h>
#include"main.h"
void displayMenu(void)
{
	printf("\n==============STUDENT GRADE MANAGER ===================\n");
	printf("1.Add a New Student\n");
	printf("2.Remove a Student\n");
	printf("3.Search for a Student\n");
	printf("4.Record Student Grades\n");
	printf("5.Calculate Student Average\n");
	printf("6.Display All Students and Grades\n");
	printf("7.Update Student Information\n");
	printf("8.Update Student Grades\n");
	printf("9.Exit\n");
}

int getMenuChoice(void)
{
	int choice;
	int c;
	printf("Enter your choice : ");
	if (scanf_s("%d", &choice) != 1)
	{
		while ((c = getchar()) != '\n' && c != EOF)
		{
		}
		printf("Invalid input, please enter numbers only\n");
		return 0;
	}
	while ((c = getchar()) != '\n' && c != EOF)
	{
	}
	if (choice < 1 || choice > 9)
	{
		printf("Invalid choice, please select a number from 1 to 9\n");
		return 0;
	}
	return choice;
}
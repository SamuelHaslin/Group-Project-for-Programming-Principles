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
    int choice = 0;
    int result = 0;
    int ch = 0;

    printf("Enter your choice : ");
    result = scanf_s("%d", &choice);

    // scanf_s leaves the Enter key (and any extra typing) waiting.
    // Read and throw it away so the next question starts clean.
    ch = fgetc(stdin);
    while (ch != '\n' && ch != EOF)
    {
        ch = fgetc(stdin);
    }

    if (result == EOF)
    {
        return 9;   // keyboard input ended (Ctrl+Z), so exit the program
    }
    if (result != 1)
    {
        printf("invalid input, please enter numbers only\n");
        return 0;
    }
    if (choice < 1 || choice > 9)
    {
        printf("Invalid choice, please select a number from 1 to 9\n");
        return 0;
    }
    return choice;
}
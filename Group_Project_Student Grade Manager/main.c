#include<stdio.h>
#include "main.h"
#include "student.h"
#include "grading.h"
#include "interactive.h"

int main()
{
	int choice;
	do
	{
		displayMenu();
		choice = getMenuChoice();
		switch (choice)
		{
		case 1 :
			printf("Add a new student selected \n");
			addStudent();
			break;
		case 2 :
			printf("Remove a student selected \n");
			removeStudent();
			break;
		case 3 :
			printf("Search for a student selected \n");
			searchStudent();
			break;
		case 4:
			printf("Record student grade selected \n");
			EnterGrades(); 
			break;
		case 5 :
			printf("Calculate the student average selected \n");
			break;
		case 6 :
			printf("display all students and grades selected \n");
			displayAllStudents();
			break;
		case 7 :
			printf("update  student information selected \n");
			updateStudent();
			break;
		case 8 :
			printf("Exiting student grade manager \n");
			break;
		default :
			printf("Invalid choice entered \n");
			break;
		}
	} while (choice != 8);
	return 0;
}
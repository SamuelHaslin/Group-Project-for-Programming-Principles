#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student {
	int studentId;
	char name[50];
	struct student* next;
};

int main()
{
	struct student* student1 = NULL;
	struct student* student2 = NULL;
	struct student* student3 = NULL;

	student1 = malloc(sizeof(struct student));
	student2 = malloc(sizeof(struct student));
	student3 = malloc(sizeof(struct student));

	if (student1 == NULL || student2 == NULL || student3 == NULL)
	{
		printf("Memory is not allocated");
		return 1;
		
	}

	student1->studentId = 1;
	strcpy_s(student1->name, sizeof(student1->name), "Samuel");
	student1->next = student2;

	student2->studentId = 2;
	strcpy_s(student2->name, sizeof(student2->name), "Haslin");
	student2->next = student3;

	student3->studentId = 3;
	strcpy_s(student3->name, sizeof(student3->name), "Samuel");
	student3->next = NULL;

	struct student* temp;
	
	temp = student1;
	while (temp != NULL)
	{
		printf("Student ID = %d\n", temp->studentId);
		printf("Student Name = %s\n\n", temp->name);
		temp = temp->next;

	}

	free(student1);
	free(student2);
	free(student3);
	student1 = NULL;
	student2 = NULL;
	student3 = NULL;
	return 0;
}

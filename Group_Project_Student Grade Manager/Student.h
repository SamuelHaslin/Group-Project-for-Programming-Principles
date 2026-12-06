#pragma once
#include<stdio.h>
struct Student
{
    int studentID;
    char firstName[50];
    char lastName[50];
};

void addStudent(void);
void removeStudent(void);
int studentIDExists(FILE* stdPtr, int searchID);
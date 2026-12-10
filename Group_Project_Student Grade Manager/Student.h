#pragma once
#include<stdio.h>
#define MAX_ID_LENGTH 9999999
#define MIN_ID_LENGTH 1
struct Student
{
    int studentID;
    char firstName[50];
    char lastName[50];
};

void addStudent(void);
void removeStudent(void);
int studentIDExists(FILE* stdPtr, int searchID);
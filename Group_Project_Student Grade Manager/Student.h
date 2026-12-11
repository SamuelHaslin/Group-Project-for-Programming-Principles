#pragma once
#include<stdio.h>
//Creates the Max id and minimum id that should be accepted
#define MAX_ID_LENGTH 9999999
#define MIN_ID_LENGTH 1

//Creates a linked list for the students
struct Student
{
    //variables for storing the student information
    int studentID;
    char firstName[50];
    char lastName[50];
};

//calls the funtion of adding a student
void addStudent(void);
//calls the function of removing a student
void removeStudent(void);
//Calls the function of checking is student id exists
int studentIDExists(FILE* stdPtr, int searchID);
//Chcking the whole part of the id entered by the user
int readStudentID(int* studentID);
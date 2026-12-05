#pragma once

struct Student
{
    int studentID;
    char firstName[50];
    char lastName[50];
    int age;
};

void addStudent(void);
void removeStudent(void);
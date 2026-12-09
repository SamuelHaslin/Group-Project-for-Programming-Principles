#pragma once
#define MAX_GRADES 20

struct grades
{
	int testGrades[MAX_GRADES];
	int assignGrades[MAX_GRADES];

	int testCount; 
	int assignCount; 
};

int EnterGrades(void);
void showStudentAverage(void);
void updateStudentGrade(void);

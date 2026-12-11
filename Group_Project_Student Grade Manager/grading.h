#pragma once
#define MAX_GRADES 20

struct grades
{
	float testGrades[MAX_GRADES];
	float assignGrades[MAX_GRADES];

	int testCount; 
	int assignCount; 
};

int EnterGrades(void);
void showStudentAverage(void);
void updateStudentGrade(void);


// validation.h
// Author: Dubem Obinna-Esiowu
// Purpose: Rules for what counts as a valid student ID, name and course
//          code, plus a check of every student stored in the file.

#pragma once
#include "student.h"

#define MAX_NAME_LENGTH 49
#define MIN_STUDENT_ID 1
#define MAX_STUDENT_ID 9999999
#define MIN_COURSE_CODE_LENGTH 4
#define MAX_COURSE_CODE_LENGTH 12

// A name has 1 to 49 characters: letters, hyphens or apostrophes only.
// Returns 1 if valid, 0 if not.
int isValidName(const char* name);

// An ID must be between MIN_STUDENT_ID and MAX_STUDENT_ID.
int isValidStudentId(int id);

// A student is valid when the ID and both names are valid.
int isValidStudent(const struct Student* student);

// A course code has 4 to 12 letters or digits, no spaces (e.g. PROG71990).
int isValidCourseCode(const char* code);

// Changes any lower-case letters in a course code to capitals.
void normalizeCourseCode(char* code);

// Checks every student in students.txt, prints each problem it finds
// (bad record, duplicate ID, unreadable line) and returns the number of
// problems, or -1 if the file cannot be opened.
int validateAllStudents(void);
//Reading the id of a student in the registration
int readStudentID(int* studentID);
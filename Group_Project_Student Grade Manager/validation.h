// File:    validation.h
// Author:  Dubem Obinna-Esiowu
// Purpose: Functions that check student information is valid

#pragma once

#include "student.h"

#define MAX_NAME_LENGTH 49      // student.h stores 50 characters including '\0'
#define MIN_STUDENT_ID  1       // placeholder rule: agree this with the group
#define MAX_STUDENT_ID  9999999

// Returns 1 if name is 1 to 49 characters and contains only letters,
// hyphens or apostrophes (no spaces or digits). Returns 0 otherwise,
// including when name is NULL.
int isValidName(const char* name);

// Returns 1 if id is between MIN_STUDENT_ID and MAX_STUDENT_ID.
int isValidStudentId(int id);

// Returns 1 if the student's ID, first name and last name are all valid.
// Returns 0 otherwise, including when student is NULL.
int isValidStudent(const struct Student* student);

// Checks every record in the student file. Prints each problem found
// (a badly formatted line, an invalid student, or a duplicate ID) and
// returns how many problems there were. Returns -1 if the file cannot
// be opened.
int validateAllStudents(void);
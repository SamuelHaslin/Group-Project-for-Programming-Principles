// studentfile.h
// Author: Dubem Obinna-Esiowu
// Purpose: Reads every student from students.txt into an array, and writes
//          an array back to the file. The validate, update and display
//          features use these two functions instead of repeating file code.

#pragma once
#include "student.h"

#define STUDENT_FILE "students.txt"
#define MAX_STUDENTS 500

// Fills list[] with the students in the file (at most max of them).
// Returns how many students were read, or -1 if the file cannot be opened.
// *complete is set to 1 when the WHOLE file was read, and to 0 when reading
// stopped early (a badly formatted line, or more than max students).
int loadStudents(struct Student list[], int max, int* complete);

// Replaces the contents of the file with the first count students in list[].
// Returns 1 on success, or 0 if the file cannot be opened.
int saveStudents(const struct Student list[], int count);
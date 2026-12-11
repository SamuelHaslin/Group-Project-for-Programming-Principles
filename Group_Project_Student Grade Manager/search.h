// search.h
// Author: Dubem Obinna-Esiowu
// Purpose: Finds one student in students.txt, by ID or by name.

#pragma once
#include "student.h"

// Looks for the student with this ID. If found, the student's details are
// copied into *found and 1 is returned. Returns 0 if there is no such
// student, the file cannot be opened, or found is NULL.
int findStudentById(int searchID, struct Student* found);

// Looks for the first student whose first AND last name match exactly
// (capital letters count). Returns 1 and fills *found, or returns 0.
int findStudentByName(const char* firstName, const char* lastName, struct Student* found);
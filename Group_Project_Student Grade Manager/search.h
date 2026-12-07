// File:    search.h
// Author:  Dubem Obinna-Esiowu
// Purpose: Functions that search the saved student file

#pragma once

#include "student.h"

// Looks for a student with this ID in students.txt.
// Returns 1 and copies the student into *found if there is a match.
// Returns 0 if there is no match, the file cannot be opened,
// or found is NULL.
int findStudentById(int searchID, struct Student* found);

// Looks for a student whose first AND last name match (upper/lower
// case is ignored). Returns 1 and copies the student into *found if
// there is a match, otherwise returns 0.
int findStudentByName(const char* firstName, const char* lastName,
    struct Student* found);

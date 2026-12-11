// update.h
// Author: Dubem Obinna-Esiowu
// Purpose: Changes a student's first and last name in students.txt.
//          The student ID cannot be changed, because grades are linked to it.

#pragma once

#define UPDATE_OK 0
#define UPDATE_NOT_FOUND 1
#define UPDATE_INVALID_INPUT 2
#define UPDATE_FILE_ERROR 3

// Gives the student with this ID the new names.
// Returns one of the UPDATE_ codes above.
int updateStudentRecord(int studentID, const char* newFirstName, const char* newLastName);
// File:    update.h
// Author:  Dubem Obinna-Esiowu
// Purpose: Updates the saved information of an existing student

#pragma once

#define UPDATE_OK            0
#define UPDATE_NOT_FOUND     1   // no student with that ID
#define UPDATE_INVALID_INPUT 2   // a new name failed validation
#define UPDATE_FILE_ERROR    3   // a file could not be opened or replaced

// Changes the first and last name of the student with this ID.
// The ID itself cannot be changed. Returns one of the UPDATE_ codes.
int updateStudentRecord(int studentID, const char* newFirstName,
    const char* newLastName);
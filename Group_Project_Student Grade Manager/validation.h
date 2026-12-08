// File:    validation.h
// Author:  Dubem Obinna-Esiowu
// Purpose: Functions that check student information is valid

#pragma once

#define MAX_NAME_LENGTH 49      // student.h stores 50 characters including '\0'

// Returns 1 if name is 1 to 49 characters and contains only letters,
// hyphens or apostrophes (no spaces or digits). Returns 0 otherwise,
// including when name is NULL.
int isValidName(const char* name);
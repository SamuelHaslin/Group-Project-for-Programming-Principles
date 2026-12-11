// interactive.h
// Author: Dubem Obinna-Esiowu
// Purpose: Screens that talk to the user. The menu can call these directly.

#pragma once

// Asks how to search (ID or name), then shows the student if found.
void searchStudent(void);

// Asks for a student ID and new names, then updates the student.
void updateStudent(void);

// Shows every student in students.txt as a table.
void displayAllStudents(void);
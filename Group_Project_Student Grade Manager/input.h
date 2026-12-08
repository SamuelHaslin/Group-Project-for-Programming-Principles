// File:    input.h
// Author:  Dubem Obinna-Esiowu
// Purpose: Safe keyboard input functions that detect invalid entries

#pragma once

// Reads one line from the keyboard into buffer, without the '\n'.
// Returns 1 if the whole line fit in the buffer. Returns 0 if the input
// ended or the line was longer than size - 1 characters (the extra
// characters are discarded).
int readLine(char* buffer, int size);

// Converts text to a whole number. Returns 1 and stores it in *value if
// text is only a whole number (spaces around it are allowed). Returns 0
// for anything else: empty text, letters, decimals like "4.5", extra
// characters like "12abc", or a number too big for an int.
int parseInt(const char* text, int* value);

// Shows the prompt and keeps asking until the user enters a whole number
// from min to max. Returns 1 with the number in *value, or 0 if the input
// ended (end of file).
int promptInt(const char* prompt, int min, int max, int* value);

// Shows the prompt and keeps asking until the user enters a valid name
// (see isValidName). buffer must hold at least 50 characters.
// Returns 1 with the name in buffer, or 0 if the input ended.
int promptName(const char* prompt, char* buffer, int size);
// input.h - reading and checking what gets typed

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

#define LINE_SIZE 100

// Reads one line into line[] and removes the '\n' from the end.
// Returns false if there is nothing left to read.
bool read_line(char line[], int size);

// Returns true if line[] is just this one key, upper or lower case.
bool is_key(const char line[], char key);

#endif

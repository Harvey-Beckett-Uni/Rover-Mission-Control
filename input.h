// input.h - reading and checking what gets typed

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

#define LINE_SIZE 100
#define MAX_PLAN 40

typedef enum {
    PLAN_OK,
    PLAN_EMPTY,
    PLAN_TOO_LONG,
    PLAN_BAD_LETTER
} PlanResult;

// Reads one line into line[] and removes the '\n' from the end.
// Returns false if there is nothing left to read.
bool read_line(char line[], int size);

// Returns true if line[] is just this one key, upper or lower case.
bool is_key(const char line[], char key);

// Changes plan[] to upper case and checks it only uses F, L, R and G.
// If a letter is wrong, it is stored in *bad_letter.
PlanResult check_plan(char plan[], char *bad_letter);

#endif

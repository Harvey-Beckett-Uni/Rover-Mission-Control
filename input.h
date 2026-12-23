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

// false means there's nothing left to read, like after Ctrl+D
bool read_line(char line[], int size);

bool is_key(const char line[], char key);

// also turns the plan into capitals
// bad_letter only gets set for PLAN_BAD_LETTER
PlanResult check_plan(char plan[], char *bad_letter);

#endif

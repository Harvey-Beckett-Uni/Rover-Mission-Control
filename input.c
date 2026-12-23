// input.c - reading and checking what gets typed

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "input.h"

bool read_line(char line[], int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return false;
    }

    // fgets keeps the '\n', so cut it off
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '\n') {
            line[i] = '\0';
            return true;
        }
    }

    // no '\n' means the line was too long, so bin the rest
    // or it gets read as the next answer
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    return true;
}

bool is_key(const char line[], char key)
{
    // check line[0] first, as an empty line has no line[1]
    return line[0] != '\0' && line[1] == '\0'
        && tolower((unsigned char)line[0]) == tolower((unsigned char)key);
}

PlanResult check_plan(char plan[], char *bad_letter)
{
    int length = strlen(plan);

    if (length == 0) {
        return PLAN_EMPTY;
    }
    if (length > MAX_PLAN) {
        return PLAN_TOO_LONG;
    }

    for (int i = 0; i < length; i++) {
        plan[i] = toupper((unsigned char)plan[i]);

        if (plan[i] != 'F' && plan[i] != 'L' && plan[i] != 'R' && plan[i] != 'G') {
            *bad_letter = plan[i];
            return PLAN_BAD_LETTER;
        }
    }

    return PLAN_OK;
}

// input.c - reading and checking what gets typed

#include <ctype.h>
#include <stdio.h>
#include "input.h"

bool read_line(char line[], int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return false;
    }

    // Find the '\n' and end the string there instead
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '\n') {
            line[i] = '\0';
            return true;
        }
    }

    // No '\n' means the line was too long, so throw the rest of it away
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    return true;
}

bool is_key(const char line[], char key)
{
    // Check line[0] first, so that line[1] is only read if it exists
    return line[0] != '\0' && line[1] == '\0'
        && tolower((unsigned char)line[0]) == tolower((unsigned char)key);
}

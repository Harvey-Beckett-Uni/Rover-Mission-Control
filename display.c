// display.c - everything that prints to the screen

#include <ctype.h>
#include <stdio.h>
#include "display.h"

// Only used in this file, so it is not in display.h
char rover_symbol(Direction facing);

void show_menu(void)
{
    printf("\nROVER MISSION CONTROL\n\n");
    printf("1  Map 1\n");
    printf("Q  Quit\n\n");
    printf("Your choice > ");
}

char rover_symbol(Direction facing)
{
    switch (facing) {
        case NORTH:
            return '^';
        case EAST:
            return '>';
        case SOUTH:
            return 'v';
        case WEST:
            return '<';
    }

    return '?';
}

void show_map(const Map *map, const Rover *rover)
{
    for (int row = 0; row < ROWS; row++) {
        printf(" ");
        for (int col = 0; col < COLS; col++) {
            if (row == rover->row && col == rover->col) {
                printf(" %c", rover_symbol(rover->facing));
            } else {
                printf(" %c", map->grid[row][col]);
            }
        }
        printf("\n");
    }
}

void show_planning(const Map *map, const Rover *rover)
{
    printf("\nPLAN A ROUTE\n\n");
    printf("Battery  %d\n", map->battery);
    printf("Samples  %d\n\n", map->sample_count);
    show_map(map, rover);
    printf("\n# is a rock and S is a sample. The arrow is your rover.\n");
    printf("F forward   L turn left   R turn right   G grab\n");
    printf("Every letter uses 1 battery. Type B to go back.\n\n");
    printf("Your plan > ");
}

void show_plan_error(PlanResult result, char bad_letter)
{
    switch (result) {
        case PLAN_OK:
            break;
        case PLAN_EMPTY:
            printf("\nYour plan is empty. Type a route such as FFLF.\n");
            break;
        case PLAN_TOO_LONG:
            printf("\nThat plan is too long. Use up to %d letters.\n", MAX_PLAN);
            break;
        case PLAN_BAD_LETTER:
            // isgraph is false for spaces and anything else you can't see
            if (isgraph((unsigned char)bad_letter)) {
                printf("\n%c is not a command.\n", bad_letter);
            } else {
                printf("\nYour plan has a space or unusual character in it.\n");
            }
            printf("Use F, L, R or G.\n");
            break;
    }
}

// The next three screens are placeholders until the rover can move

void show_running(const char plan[])
{
    printf("\nRUNNING\n\n");
    printf("Plan  %s\n\n", plan);
    printf("Press Enter for the next step, S to succeed or F to fail > ");
}

void show_success(void)
{
    printf("\nMISSION SUCCESS\n\n");
    printf("Press Enter to go to the menu > ");
}

void show_failure(void)
{
    printf("\nMISSION FAILED\n\n");
    printf("Press Enter to fix the plan > ");
}

void show_goodbye(void)
{
    printf("\nGoodbye!\n");
}

void show_error(const char message[])
{
    printf("\n%s\n", message);
}

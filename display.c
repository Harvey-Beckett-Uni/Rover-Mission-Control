// display.c - everything that prints to the screen

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "display.h"

#define BAR_SIZE 12

char rover_symbol(Direction facing);

void show_menu(const Save *save)
{
    printf("\nROVER MISSION CONTROL\n\n");

    for (int i = 0; i < MAP_COUNT; i++) {
        printf("%d  Map %d   ", i + 1, i + 1);

        if (i + 1 > save->unlocked) {
            printf("locked\n");
        } else if (save->best[i] == NO_SCORE) {
            printf("not finished yet\n");
        } else {
            printf("best score %d\n", save->best[i]);
        }
    }

    printf("Q  Quit\n\n");
    printf("Your choice > ");
}

void show_locked(int number)
{
    printf("\nMap %d is locked. Finish Map %d first.\n", number, number - 1);
}

void show_load_result(LoadResult result)
{
    if (result == SAVE_LOADED) {
        printf("\nWelcome back! Your progress has been loaded.\n");
    } else if (result == SAVE_MISSING) {
        printf("\nNo save file found, so this is a new game.\n");
    } else {
        printf("\nThe save file is broken, so this is a new game.\n");
    }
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
    printf("\nPLAN A ROUTE   Map %d\n\n", map->number);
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
            // spaces and tabs would look blank in the message
            if (isgraph((unsigned char)bad_letter)) {
                printf("\n%c is not a command.\n", bad_letter);
            } else {
                printf("\nYour plan has a space or unusual character in it.\n");
            }
            printf("Use F, L, R or G.\n");
            break;
    }
}

void show_mission(const Mission *mission, const char plan[])
{
    int length = strlen(plan);
    int battery = mission->rover.battery;
    int full = mission->map.battery;
    int bars = battery * BAR_SIZE / full;

    printf("Plan     %s\n", plan);
    printf("Step     %d of %d\n", mission->step, length);

    printf("Battery  [");
    for (int i = 0; i < BAR_SIZE; i++) {
        if (i < bars) {
            printf("=");
        } else {
            printf("-");
        }
    }
    printf("] %d/%d\n", battery, full);

    printf("Samples  %d of %d\n\n", mission->rover.samples, mission->map.sample_count);
    show_map(&mission->map, &mission->rover);
}

void show_running(const Mission *mission, const char plan[])
{
    printf("\nROVER MISSION CONTROL   Map %d\n\n", mission->map.number);
    show_mission(mission, plan);
    printf("\nPress Enter for the next step > ");
}

void show_success(const Mission *mission, const char plan[], int best)
{
    printf("\nMISSION SUCCESS\n\n");
    show_mission(mission, plan);
    printf("\nYou got every sample! Score: %d\n", mission->rover.battery);
    printf("Best score on this map: %d\n", best);
    printf("Press Enter to go to the menu > ");
}

void show_failure(const Mission *mission, const char plan[])
{
    printf("\nMISSION FAILED\n\n");
    show_mission(mission, plan);
    printf("\n");

    switch (mission->outcome) {
        case HIT_ROCK:
            printf("The rover hit a rock on step %d.\n", mission->step);
            break;
        case LEFT_MAP:
            printf("The rover left the map on step %d.\n", mission->step);
            break;
        case FLAT_BATTERY:
            printf("The battery went flat on step %d.\n", mission->step);
            break;
        case PLAN_ENDED:
            printf("The plan ran out before you got every sample.\n");
            break;
        default:
            break;
    }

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

// display.c - everything that prints to the screen

#include <stdio.h>
#include "display.h"

void show_menu(void)
{
    printf("\nROVER MISSION CONTROL\n\n");
    printf("1  Map 1\n");
    printf("Q  Quit\n\n");
    printf("Your choice > ");
}

// The next four screens are placeholders until the game is added

void show_planning(void)
{
    printf("\nPLANNING\n\n");
    printf("Press Enter to run the plan or B to go back > ");
}

void show_running(void)
{
    printf("\nRUNNING\n\n");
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

// display.h - everything that prints to the screen

#ifndef DISPLAY_H
#define DISPLAY_H

#include "input.h"
#include "maps.h"
#include "rover.h"

void show_menu(void);
void show_map(const Map *map, const Rover *rover);
void show_planning(const Map *map, const Rover *rover);
void show_plan_error(PlanResult result, char bad_letter);
void show_running(const char plan[]);
void show_success(void);
void show_failure(void);
void show_goodbye(void);
void show_error(const char message[]);

#endif

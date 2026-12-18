// display.h - everything that prints to the screen

#ifndef DISPLAY_H
#define DISPLAY_H

#include "input.h"
#include "maps.h"
#include "rover.h"
#include "save.h"

void show_menu(const Save *save);
void show_locked(int number);
void show_load_result(LoadResult result);
void show_map(const Map *map, const Rover *rover);
void show_planning(const Map *map, const Rover *rover);
void show_plan_error(PlanResult result, char bad_letter);
void show_mission(const Mission *mission, const char plan[]);
void show_running(const Mission *mission, const char plan[]);
void show_success(const Mission *mission, const char plan[], int best);
void show_failure(const Mission *mission, const char plan[]);
void show_goodbye(void);
void show_error(const char message[]);

#endif

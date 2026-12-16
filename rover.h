// rover.h - moving, turning and grabbing

#ifndef ROVER_H
#define ROVER_H

#include "maps.h"

typedef enum {
    DRIVING,
    WON,
    HIT_ROCK,
    LEFT_MAP,
    FLAT_BATTERY,
    PLAN_ENDED
} Outcome;

typedef struct {
    int row;
    int col;
    Direction facing;
    int battery;
    int samples;
} Rover;

typedef struct {
    Map map;
    Rover rover;
    int step;
    Outcome outcome;
} Mission;

Rover start_rover(const Map *map);
Mission start_mission(const Map *map);

void turn_left(Rover *rover);
void turn_right(Rover *rover);
Outcome move_forward(Rover *rover, const Map *map);
void grab(Rover *rover, Map *map);

void next_step(Mission *mission, const char plan[]);

#endif

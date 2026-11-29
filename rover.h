// rover.h - moving, turning and grabbing

#ifndef ROVER_H
#define ROVER_H

#include "maps.h"

typedef struct {
    int row;
    int col;
    Direction facing;
    int battery;
    int samples;    // how many it has grabbed so far
} Rover;

// Returns a rover that is ready to start this map.
Rover start_rover(const Map *map);

#endif

// rover.h - moving, turning and grabbing

#ifndef ROVER_H
#define ROVER_H

typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

typedef struct {
    int row;
    int col;
    Direction facing;
    int battery;
    int samples;    // how many it has grabbed so far
} Rover;

#endif

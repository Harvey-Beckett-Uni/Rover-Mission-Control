// rover.c - moving, turning and grabbing

#include "rover.h"

Rover start_rover(const Map *map)
{
    Rover rover;

    rover.row = map->start_row;
    rover.col = map->start_col;
    rover.facing = map->start_facing;
    rover.battery = map->battery;
    rover.samples = 0;

    return rover;
}

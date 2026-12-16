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

Mission start_mission(const Map *map)
{
    Mission mission;

    // needs its own copy of the map, as grabbing a sample wipes it off the grid
    mission.map = *map;
    mission.rover = start_rover(map);
    mission.step = 0;
    mission.outcome = DRIVING;

    return mission;
}

void turn_left(Rover *rover)
{
    // 3 rights make a left, and this way it never goes below 0
    rover->facing = (rover->facing + 3) % 4;
}

void turn_right(Rover *rover)
{
    rover->facing = (rover->facing + 1) % 4;
}

Outcome move_forward(Rover *rover, const Map *map)
{
    int row = rover->row;
    int col = rover->col;

    switch (rover->facing) {
        case NORTH:
            row--;
            break;
        case EAST:
            col++;
            break;
        case SOUTH:
            row++;
            break;
        case WEST:
            col--;
            break;
    }

    // check the edge before the rock, or it would read outside the grid
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return LEFT_MAP;
    }
    if (map->grid[row][col] == '#') {
        return HIT_ROCK;
    }

    rover->row = row;
    rover->col = col;
    return DRIVING;
}

void grab(Rover *rover, Map *map)
{
    if (map->grid[rover->row][rover->col] == 'S') {
        map->grid[rover->row][rover->col] = '.';
        rover->samples++;
    }
}

void next_step(Mission *mission, const char plan[])
{
    char letter = plan[mission->step];

    mission->step++;
    mission->rover.battery--;

    if (letter == 'F') {
        mission->outcome = move_forward(&mission->rover, &mission->map);
    } else if (letter == 'L') {
        turn_left(&mission->rover);
    } else if (letter == 'R') {
        turn_right(&mission->rover);
    } else if (letter == 'G') {
        grab(&mission->rover, &mission->map);
    }

    if (mission->outcome != DRIVING) {
        return;
    }

    // win goes first so the last sample still counts if it used the last battery
    if (mission->rover.samples == mission->map.sample_count) {
        mission->outcome = WON;
    } else if (mission->rover.battery == 0) {
        mission->outcome = FLAT_BATTERY;
    } else if (plan[mission->step] == '\0') {
        mission->outcome = PLAN_ENDED;
    }
}

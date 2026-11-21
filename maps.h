// maps.h - the maps the rover can explore

#ifndef MAPS_H
#define MAPS_H

#include "rover.h"

#define ROWS 5
#define COLS 8

typedef struct {
    char grid[ROWS][COLS + 1];    // + 1 leaves room for '\0' on each row
    int start_row;
    int start_col;
    Direction start_facing;
    int battery;
    int sample_count;
} Map;

#endif

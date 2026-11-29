// maps.c - the maps the rover can explore

#include "maps.h"

// In every map, . is empty ground, # is a rock and S is a sample
Map get_map_1(void)
{
    Map map = {
        {
            "...#...S",
            ".#....#.",
            "...#....",
            ".#..S...",
            "...#...."
        },
        4, 0, EAST,    // start row, start column and facing
        24,            // battery
        2              // samples
    };

    return map;
}

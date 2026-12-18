// maps.c - the maps the rover can explore

#include "maps.h"

// . is empty ground, # is a rock and S is a sample
// after each grid: start row, start col, facing, battery, samples
Map get_map(int number)
{
    Map maps[MAP_COUNT] = {
        {
            1,
            {
                "...#...S",
                ".#....#.",
                "...#....",
                ".#..S...",
                "...#...."
            },
            4, 0, EAST, 24, 2
        },
        {
            2,
            {
                "S..#....",
                ".#...#.S",
                "...#....",
                "#.#..#..",
                "...S...#"
            },
            2, 4, EAST, 34, 3
        },
        {
            3,
            {
                "..#....S",
                "S.#.#...",
                ".#..#.#.",
                "...#....",
                ".#...#.S"
            },
            4, 2, NORTH, 38, 3
        }
    };

    // maps count from 1 but arrays count from 0
    return maps[number - 1];
}

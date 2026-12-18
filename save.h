// save.h - saving and loading progress

#ifndef SAVE_H
#define SAVE_H

#include <stdbool.h>
#include "maps.h"

#define SAVE_FILE "save.txt"
#define NO_SCORE -1

typedef struct {
    int unlocked;
    int best[MAP_COUNT];
} Save;

typedef enum {
    SAVE_LOADED,
    SAVE_MISSING,
    SAVE_BROKEN
} LoadResult;

Save new_save(void);
void record_win(Save *save, int number, int score);
bool write_save(const char filename[], const Save *save);
LoadResult load_save(const char filename[], Save *save);

#endif

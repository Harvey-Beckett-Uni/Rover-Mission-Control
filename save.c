// save.c - saving and loading progress

#include <stdio.h>
#include "save.h"

bool read_numbers(FILE *file, Save *save);

Save new_save(void)
{
    Save save;

    save.unlocked = 1;
    for (int i = 0; i < MAP_COUNT; i++) {
        // can't use 0 for "not finished", as 0 is a real score
        save.best[i] = NO_SCORE;
    }

    return save;
}

void record_win(Save *save, int number, int score)
{
    if (score > save->best[number - 1]) {
        save->best[number - 1] = score;
    }

    // only unlock when it's the newest map, not when replaying an old one
    if (number == save->unlocked && number < MAP_COUNT) {
        save->unlocked++;
    }
}

bool write_save(const char filename[], const Save *save)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        return false;
    }

    fprintf(file, "unlocked %d\n", save->unlocked);
    for (int i = 0; i < MAP_COUNT; i++) {
        fprintf(file, "best %d\n", save->best[i]);
    }

    fclose(file);
    return true;
}

LoadResult load_save(const char filename[], Save *save)
{
    *save = new_save();

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return SAVE_MISSING;
    }

    // read into a spare one, so a half-broken file can't mess up the real save
    Save loaded = new_save();
    bool good = read_numbers(file, &loaded);
    fclose(file);

    if (!good) {
        return SAVE_BROKEN;
    }

    *save = loaded;
    return SAVE_LOADED;
}

bool read_numbers(FILE *file, Save *save)
{
    if (fscanf(file, " unlocked %d", &save->unlocked) != 1) {
        return false;
    }
    if (save->unlocked < 1 || save->unlocked > MAP_COUNT) {
        return false;
    }

    for (int i = 0; i < MAP_COUNT; i++) {
        if (fscanf(file, " best %d", &save->best[i]) != 1) {
            return false;
        }

        // nobody can finish with more battery than the map starts with
        Map map = get_map(i + 1);
        if (save->best[i] < NO_SCORE || save->best[i] > map.battery) {
            return false;
        }
    }

    // the numbers can all be fine and still have junk after them
    char extra;
    if (fscanf(file, " %c", &extra) == 1) {
        return false;
    }

    return true;
}

// tests.c - a separate program that tests the game rules

#include <stdio.h>
#include "input.h"
#include "maps.h"
#include "rover.h"
#include "save.h"

// not save.txt, or running the tests would wipe your real progress
#define TEST_FILE "test_save.txt"

int passed = 0;
int failed = 0;

void check(const char name[], int expected, int actual);
Mission run_plan(Map map, const char plan[]);
LoadResult load_text(const char text[], Save *save);

void test_rover(void);
void test_missions(void);
void test_plans(void);
void test_saves(void);

int main(void)
{
    test_rover();
    test_missions();
    test_plans();
    test_saves();

    printf("\n%d passed, %d failed\n", passed, failed);

    if (failed > 0) {
        return 1;
    }
    return 0;
}

void check(const char name[], int expected, int actual)
{
    if (expected == actual) {
        printf("PASS  ");
        passed++;
    } else {
        printf("FAIL  ");
        failed++;
    }

    printf("%-42s expected %3d, got %3d\n", name, expected, actual);
}

Mission run_plan(Map map, const char plan[])
{
    Mission mission = start_mission(&map);

    while (mission.outcome == DRIVING) {
        next_step(&mission, plan);
    }

    return mission;
}

LoadResult load_text(const char text[], Save *save)
{
    FILE *file = fopen(TEST_FILE, "w");

    if (file != NULL) {
        fprintf(file, "%s", text);
        fclose(file);
    }

    return load_save(TEST_FILE, save);
}

void test_rover(void)
{
    printf("\nRover\n");

    Map map = get_map(1);
    Mission mission = start_mission(&map);
    next_step(&mission, "FF");
    check("Forward facing east: column", 1, mission.rover.col);
    check("Forward facing east: battery", 23, mission.rover.battery);

    Rover rover = start_rover(&map);
    rover.facing = NORTH;
    turn_left(&rover);
    check("Left from north faces west", WEST, rover.facing);
    turn_right(&rover);
    check("Right from west faces north", NORTH, rover.facing);

    // map 1 starts in the bottom left, so turning right points it off the map
    mission = run_plan(map, "RF");
    check("Forward at the edge fails", LEFT_MAP, mission.outcome);
    check("Forward at the edge: row stays the same", 4, mission.rover.row);

    mission = run_plan(map, "FFF");
    check("Forward into a rock fails", HIT_ROCK, mission.outcome);
    check("Forward into a rock: column stays the same", 2, mission.rover.col);
}

void test_missions(void)
{
    printf("\nMissions\n");

    Mission mission = run_plan(get_map(1), "FFLFRFFGLFRFFFLFFG");
    check("Map 1 can be won", WON, mission.outcome);
    check("Map 1 score", 6, mission.rover.battery);

    mission = run_plan(get_map(2), "FFFLFLGFLFFFRFFFGFFRFFLFRFFG");
    check("Map 2 can be won", WON, mission.outcome);
    mission = run_plan(get_map(3), "FLFFRFFLLGFFLFFLFRFLFFRFFFFRGFFFFG");
    check("Map 3 can be won", WON, mission.outcome);

    Map map = get_map(1);
    map.battery = 18;
    mission = run_plan(map, "FFLFRFFGLFRFFFLFFG");
    check("Last sample on 1 battery wins", WON, mission.outcome);
    check("Last sample on 1 battery: score", 0, mission.rover.battery);

    map.battery = 17;
    mission = run_plan(map, "FFLFRFFGLFRFFFLFFG");
    check("One battery short goes flat", FLAT_BATTERY, mission.outcome);

    mission = run_plan(get_map(1), "FG");
    check("Plan ends with samples left", PLAN_ENDED, mission.outcome);
    check("Grab on empty ground gets nothing", 0, mission.rover.samples);
}

void test_plans(void)
{
    printf("\nPlans\n");

    char bad_letter = ' ';

    char good[] = "fflrg";
    check("Lower case plan is accepted", PLAN_OK, check_plan(good, &bad_letter));

    char typo[] = "FFX";
    check("FFX is rejected", PLAN_BAD_LETTER, check_plan(typo, &bad_letter));
    check("FFX blames the X", 'X', bad_letter);

    char empty[] = "";
    check("Empty plan is rejected", PLAN_EMPTY, check_plan(empty, &bad_letter));

    char full[MAX_PLAN + 2];
    for (int i = 0; i < MAX_PLAN + 1; i++) {
        full[i] = 'F';
    }
    full[MAX_PLAN + 1] = '\0';
    check("41 letters is too long", PLAN_TOO_LONG, check_plan(full, &bad_letter));
    full[MAX_PLAN] = '\0';
    check("40 letters is accepted", PLAN_OK, check_plan(full, &bad_letter));
}

void test_saves(void)
{
    printf("\nSaves\n");

    Save save = new_save();
    record_win(&save, 1, 0);
    check("Winning map 1 unlocks map 2", 2, save.unlocked);
    check("A score of 0 still counts", 0, save.best[0]);

    record_win(&save, 1, 6);
    record_win(&save, 1, 4);
    check("A worse score doesn't replace the best", 6, save.best[0]);
    check("Replaying map 1 doesn't unlock map 3", 2, save.unlocked);

    Save loaded;
    write_save(TEST_FILE, &save);
    check("Saved game loads", SAVE_LOADED, load_save(TEST_FILE, &loaded));
    check("Saved game keeps the best score", 6, loaded.best[0]);

    remove(TEST_FILE);
    check("Missing file starts a new game", SAVE_MISSING, load_save(TEST_FILE, &loaded));

    check("Random text is rejected", SAVE_BROKEN, load_text("hello 123", &loaded));
    check("Random text gives a fresh save", 1, loaded.unlocked);
    check("Empty file is rejected", SAVE_BROKEN, load_text("", &loaded));
    check("Impossible score is rejected", SAVE_BROKEN,
          load_text("unlocked 1\nbest 99\nbest -1\nbest -1\n", &loaded));
    check("Extra text on the end is rejected", SAVE_BROKEN,
          load_text("unlocked 1\nbest -1\nbest -1\nbest -1\nhello\n", &loaded));

    remove(TEST_FILE);
}

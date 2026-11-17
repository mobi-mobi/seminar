/*
 * Subor:     test_helpers.c
 * Ucel:      pomocne funkcie pre testy: pevna mapa, spustenie hry, citanie vystupu
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rescue.h"
#include "map.h"
#include "movement.h"
#include "test_helpers.h"

static void add_test_location(GameState *gs, int idx, int x, int y, const char *name,
                              Terrain terrain, LocationState state, Hazard hazard)
{
    Location *loc = &gs->locations[idx];
    int d;

    memset(loc, 0, sizeof *loc);
    strcpy(loc->name, name);
    loc->x = x;
    loc->y = y;
    loc->terrain = terrain;
    loc->state = state;
    loc->hazard = hazard;
    for (d = 0; d < NUM_DIRECTIONS; d++) {
        loc->neighbors[d] = NO_LOCATION;
    }
    gs->grid[y][x] = idx;
}

void setup_test_game(GameState *gs)
{
    int x, y;

    init_game(gs, 1);
    for (y = 0; y < MAP_SIZE; y++) {
        for (x = 0; x < MAP_SIZE; x++) {
            gs->grid[y][x] = NO_LOCATION;
        }
    }
    add_test_location(gs, 0, 2, 2, "Zakladna", TERRAIN_BASE, STATE_SAFE, HAZARD_NONE);
    add_test_location(gs, 1, 2, 1, "Les", TERRAIN_FOREST, STATE_SAFE, HAZARD_NONE);
    add_test_location(gs, 2, 3, 2, "Dedina", TERRAIN_VILLAGE, STATE_DANGEROUS, HAZARD_NONE);
    add_test_location(gs, 3, 2, 0, "Vrch", TERRAIN_MOUNTAIN, STATE_DAMAGED, HAZARD_FIRE);
    add_test_location(gs, 4, 1, 2, "Rieka", TERRAIN_RIVER, STATE_SAFE, HAZARD_LANDSLIDE);
    gs->location_count = 5;
    map_connect(gs, 0, DIR_NORTH);
    map_connect(gs, 0, DIR_EAST);
    map_connect(gs, 0, DIR_WEST);
    map_connect(gs, 1, DIR_NORTH);
    gs->locations[1].survivors = 3;
    gs->locations[1].injured = 1;
    gs->locations[2].survivors = 2;
    gs->locations[2].injured = 2;
    gs->stats.total_survivors = 5;
    gs->current = BASE_INDEX;
    gs->previous = BASE_INDEX;
}

int run_game_with_input(unsigned int seed, const char *input_file, const char *out_file)
{
    char command[256];

#ifdef _WIN32
    sprintf(command, "rescue.exe %u < %s > %s", seed, input_file, out_file);
#else
    sprintf(command, "./rescue %u < %s > %s", seed, input_file, out_file);
#endif
    return system(command);
}

int file_contains(const char *path, const char *text)
{
    char line[512];
    FILE *f = fopen(path, "r");
    int found = 0;

    if (f == NULL) {
        return 0;
    }
    while (!found && fgets(line, sizeof line, f) != NULL) {
        if (strstr(line, text) != NULL) {
            found = 1;
        }
    }
    fclose(f);
    return found;
}

int files_equal(const char *path_a, const char *path_b)
{
    FILE *a = fopen(path_a, "r");
    FILE *b = fopen(path_b, "r");
    int ca, cb, same = 1;

    if (a == NULL || b == NULL) {
        same = 0;
    }
    while (same) {
        ca = fgetc(a);
        cb = fgetc(b);
        if (ca != cb) {
            same = 0;
        } else if (ca == EOF) {
            break;
        }
    }
    if (a != NULL) {
        fclose(a);
    }
    if (b != NULL) {
        fclose(b);
    }
    return same;
}

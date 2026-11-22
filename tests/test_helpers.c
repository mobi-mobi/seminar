/*
 * Subor:     test_helpers.c
 * Ucel:      pomocne funkcie pre testy: pevna mapa a pripraveny vstup
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#include <stdio.h>
#include <string.h>
#include "rescue.h"
/* test.h sa tu nezahrna: jeho pocitadla by boli nepouzite */

static void add(GameState *gs, int idx, int x, int y, const char *name,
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
    for (d = 0; d < 4; d++) {
        loc->neighbors[d] = NO_ROAD;
    }
    gs->grid[y][x] = idx;
}

static void link(GameState *gs, int a, int b, Direction dir, Direction back)
{
    gs->locations[a].neighbors[dir] = b;
    gs->locations[b].neighbors[back] = a;
}

void setup_test_game(GameState *gs)
{
    int x, y;

    memset(gs, 0, sizeof *gs);
    for (y = 0; y < MAP_SIZE; y++) {
        for (x = 0; x < MAP_SIZE; x++) {
            gs->grid[y][x] = NO_ROAD;
        }
    }
    add(gs, 0, 2, 2, "Zakladna", TERRAIN_BASE, SAFE, HAZARD_NONE);
    add(gs, 1, 2, 1, "Les", TERRAIN_FOREST, SAFE, HAZARD_NONE);
    add(gs, 2, 3, 2, "Dedina", TERRAIN_VILLAGE, DANGEROUS, HAZARD_NONE);
    add(gs, 3, 2, 0, "Vrch", TERRAIN_MOUNTAIN, DAMAGED, HAZARD_FIRE);
    add(gs, 4, 1, 2, "Rieka", TERRAIN_RIVER, SAFE, HAZARD_NONE);
    gs->location_count = 5;
    link(gs, 0, 1, NORTH, SOUTH);
    link(gs, 0, 2, EAST, WEST);
    link(gs, 0, 4, WEST, EAST);
    link(gs, 1, 3, NORTH, SOUTH);
    gs->locations[1].survivors = 3;
    gs->locations[1].injured = 1;
    gs->locations[2].survivors = 2;
    gs->locations[2].injured = 2;
    gs->total_survivors = 5;
    gs->team.water = START_WATER;
    gs->team.food = START_FOOD;
    gs->team.medkit = START_MEDKIT;
    gs->team.repair_kit = START_REPAIR_KIT;
    gs->team.strength = 100;
    gs->vehicle.fuel = START_FUEL;
    gs->vehicle.condition = 100;
    gs->result = RUNNING;
}

void set_input(const char *text)
{
    FILE *f = fopen("tests/vstup.tmp", "w");

    if (f != NULL) {
        fputs(text, f);
        fclose(f);
    }
    if (freopen("tests/vstup.tmp", "r", stdin) == NULL) {
        printf("Neda sa otvorit tests/vstup.tmp (spustaj testy z korena projektu).\n");
    }
}

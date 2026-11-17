/*
 * Subor:     test_map.c
 * Ucel:      testy generovania mapy pre seedy 1 az 1000
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#include <stdio.h>
#include <string.h>
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "movement.h"

#define SEED_COUNT 1000

/* @TASK matej base_ok: kontrola vlastnosti zakladne */
static int base_ok(const GameState *gs)
{
    /* @BEGIN */
    const Location *b = &gs->locations[BASE_INDEX];

    return b->x == MAP_SIZE / 2 && b->y == MAP_SIZE / 2
           && gs->grid[b->y][b->x] == BASE_INDEX
           && b->terrain == TERRAIN_BASE && b->state == STATE_SAFE
           && b->hazard == HAZARD_NONE && b->survivors == 0;
    /* @END */
}

/* Kazda cesta vedie aj spat a vedie na susedne policko mriezky. */
/* @TASK matej roads_ok: kontrola obojsmernosti ciest */
static int roads_ok(const GameState *gs)
{
    /* @BEGIN */
    int i, d, n, nx, ny;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < NUM_DIRECTIONS; d++) {
            n = gs->locations[i].neighbors[d];
            if (gs->locations[i].blocked[d]) {
                return 0;                     /* na zaciatku nic nie je zablokovane */
            }
            if (n == NO_LOCATION) {
                continue;
            }
            if (gs->locations[n].neighbors[opposite_direction((Direction)d)] != i) {
                return 0;
            }
            if (!neighbor_cell(gs->locations[i].x, gs->locations[i].y, (Direction)d, &nx, &ny)
                || gs->grid[ny][nx] != n) {
                return 0;
            }
        }
    }
    return 1;
    /* @END */
}

static int locations_ok(const GameState *gs)
{
    int i, k, sum = 0;
    const Location *a;

    for (i = 0; i < gs->location_count; i++) {
        a = &gs->locations[i];
        sum += a->survivors;
        if (a->name[0] == '\0' || a->injured < 0 || a->injured > a->survivors
            || a->survivors > SURVIVORS_MAX) {
            return 0;
        }
        if ((a->state == STATE_SAFE) != (a->hazard == HAZARD_NONE)) {
            return 0;                         /* nebezpecenstvo iba na nebezpecnych miestach */
        }
        for (k = 0; k < i; k++) {
            if (strcmp(a->name, gs->locations[k].name) == 0) {
                return 0;                     /* nazvy sa neopakuju */
            }
        }
    }
    return sum == gs->stats.total_survivors;
}

static void test_many_seeds(void)
{
    GameState gs;
    unsigned int seed;
    int count_ok = 1, base = 1, roads = 1, connected = 1, survivors = 1, locs = 1;

    for (seed = 1; seed <= SEED_COUNT; seed++) {
        init_random(seed);
        init_game(&gs, seed);
        if (gs.location_count < MIN_LOCATIONS || gs.location_count > MAX_LOCATIONS) {
            count_ok = 0;
        }
        base = base && base_ok(&gs);
        roads = roads && roads_ok(&gs);
        connected = connected && map_is_connected(&gs);
        survivors = survivors && count_survivor_locations(&gs) >= MIN_SURVIVOR_LOCATIONS;
        locs = locs && locations_ok(&gs);
    }
    CHECK(count_ok, "mapa ma 6 az 10 lokacii (seedy 1-1000)");
    CHECK(base, "zakladna je v strede, bezpecna, bez prezivsich (seedy 1-1000)");
    CHECK(roads, "cesty su obojsmerne a vedu na susedne policko (seedy 1-1000)");
    CHECK(connected, "mapa je suvisla (seedy 1-1000)");
    CHECK(survivors, "prezivsi su aspon na 2 lokaciach (seedy 1-1000)");
    CHECK(locs, "nazvy sa neopakuju, zraneni <= prezivsi, nebezpecenstvo sedi so stavom");
}

/* @TASK matej test_same_seed_same_map: rovnaky seed da rovnaku mapu */
static void test_same_seed_same_map(void)
{
    /* @BEGIN */
    GameState a, b;
    int i, same = 1;

    init_random(77);
    init_game(&a, 77);
    init_random(77);
    init_game(&b, 77);
    same = a.location_count == b.location_count;
    for (i = 0; same && i < a.location_count; i++) {
        same = strcmp(a.locations[i].name, b.locations[i].name) == 0
               && a.locations[i].terrain == b.locations[i].terrain
               && a.locations[i].survivors == b.locations[i].survivors
               && memcmp(a.locations[i].neighbors, b.locations[i].neighbors,
                         sizeof a.locations[i].neighbors) == 0;
    }
    CHECK(same, "rovnaky seed da rovnaku mapu");
    /* @END */
}

static void test_blocking(void)
{
    GameState gs;
    int d, other = NO_LOCATION;

    init_random(3);
    init_game(&gs, 3);
    for (d = 0; d < NUM_DIRECTIONS && other == NO_LOCATION; d++) {
        other = gs.locations[BASE_INDEX].neighbors[d];
    }
    d--;
    map_set_blocked(&gs, BASE_INDEX, (Direction)d, 1);
    CHECK(gs.locations[BASE_INDEX].blocked[d]
          && gs.locations[other].blocked[opposite_direction((Direction)d)],
          "map_set_blocked zablokuje cestu v oboch smeroch");
    map_set_blocked(&gs, BASE_INDEX, (Direction)d, 0);
    CHECK(!gs.locations[BASE_INDEX].blocked[d]
          && !gs.locations[other].blocked[opposite_direction((Direction)d)],
          "map_set_blocked odblokuje cestu v oboch smeroch");
}

int main(void)
{
    test_many_seeds();
    test_same_seed_same_map();
    test_blocking();
    return TEST_SUMMARY();
}

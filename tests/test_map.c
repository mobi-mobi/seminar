/*
 * Subor:     test_map.c
 * Ucel:      testy mapy (seedy 1 az 1000) a presunu timu
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#include <string.h>
#include "test.h"
#include "utils.h"
#include "map.h"

/* @TASK matej 3 check_base: je zakladna v strede, bezpecna a bez ludi? */
static int check_base(const GameState *gs)
{
    /* @BEGIN */
    const Location *b = &gs->locations[BASE];

    return b->x == 2 && b->y == 2 && gs->grid[2][2] == BASE && b->terrain == TERRAIN_BASE
           && b->state == SAFE && b->hazard == HAZARD_NONE && b->survivors == 0;
    /* @END */
}

/* @TASK matej 3 check_roads: vedie kazda cesta aj spat? */
static int check_roads(const GameState *gs)
{
    /* @BEGIN */
    int i, d, n;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < 4; d++) {
            n = gs->locations[i].neighbors[d];
            if (n != NO_ROAD && gs->locations[n].neighbors[opposite_direction((Direction)d)] != i) {
                return 0;
            }
        }
    }
    return 1;
    /* @END */
}

static int count_groups(const GameState *gs)
{
    int i, groups = 0;

    for (i = 0; i < gs->location_count; i++) {
        groups += gs->locations[i].survivors > 0;
    }
    return groups;
}

static void test_many_seeds(void)
{
    GameState gs;
    unsigned int seed;
    int count = 1, base = 1, roads = 1, connected = 1, groups = 1;

    for (seed = 1; seed <= 1000; seed++) {
        memset(&gs, 0, sizeof gs);
        init_random(seed);
        init_map(&gs);
        count = count && gs.location_count >= MIN_LOCATIONS && gs.location_count <= MAX_LOCATIONS;
        base = base && check_base(&gs);
        roads = roads && check_roads(&gs);
        connected = connected && map_is_connected(&gs);
        groups = groups && count_groups(&gs) >= 2;
    }
    CHECK(count, "mapa ma 6 az 10 miest (seedy 1-1000)");
    CHECK(base, "zakladna je v strede, bezpecna, bez prezivsich (seedy 1-1000)");
    CHECK(roads, "vsetky cesty su obojsmerne (seedy 1-1000)");
    CHECK(connected, "mapa je suvisla (seedy 1-1000)");
    CHECK(groups, "prezivsi su aspon na 2 miestach (seedy 1-1000)");
}

/* @TASK matej 3 test_same_seed: rovnaky seed da rovnaku mapu */
static void test_same_seed(void)
{
    /* @BEGIN */
    GameState a, b;

    memset(&a, 0, sizeof a);
    memset(&b, 0, sizeof b);
    init_random(77);
    init_map(&a);
    init_random(77);
    init_map(&b);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "Scenar 9: rovnaky seed da rovnaku mapu");
    /* @END */
}

static void test_move(void)
{
    GameState gs, before;

    setup_test_game(&gs);
    before = gs;
    CHECK(!move_team(&gs, SOUTH) && memcmp(&gs, &before, sizeof gs) == 0,
          "Scenar 3: neexistujuca cesta sa odmietne a nic sa nezmeni");
    gs.locations[0].blocked[NORTH] = 1;
    CHECK(!move_team(&gs, NORTH) && gs.current == BASE, "zablokovanou cestou sa ist neda");
    gs.locations[0].blocked[NORTH] = 0;
    CHECK(move_team(&gs, NORTH) && gs.current == 1 && gs.vehicle.fuel == 100 - 8 && gs.steps == 1,
          "Scenar 2: presun do lesa vozidlom: 8 paliva, 1 krok");
    CHECK(move_team(&gs, NORTH) && gs.team.strength == 95, "na mieste s poziarom tim strati 5 % sil");

    setup_test_game(&gs);
    gs.vehicle.fuel = 0;
    CHECK(move_team(&gs, NORTH) && gs.vehicle.fuel == 0 && gs.team.strength == 90 && gs.steps == 2,
          "Scenar 8: bez paliva vozidlo nejde, tim ide pesky (-10 % sil, 2 kroky)");
    setup_test_game(&gs);
    gs.vehicle.broken = 1;
    gs.team.strength = 10;
    CHECK(!move_team(&gs, NORTH) && gs.current == BASE, "pokazene vozidlo a slaby tim: presun nejde");
}

int main(void)
{
    test_many_seeds();
    test_same_seed();
    test_move();
    return TEST_SUMMARY();
}

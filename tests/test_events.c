/*
 * Subor:     test_events.c
 * Ucel:      testy nahodnych udalosti
 * Vlastnik:  Matej
 * Tyzden:    6
 */
#include "test.h"
#include "utils.h"
#include <string.h>
#include "map.h"
#include "events.h"

static int count_blocked(const GameState *gs)
{
    int i, d, n = 0;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < 4; d++) {
            n += gs->locations[i].blocked[d];
        }
    }
    return n;
}

/* Sucet stavov vsetkych miest (bezpecna 0, poskodena 1, nebezpecna 2). */
static int sum_states(const GameState *gs)
{
    int i, sum = 0;

    for (i = 0; i < gs->location_count; i++) {
        sum += gs->locations[i].state;
    }
    return sum;
}

/* @TASK matej 6 test_pause: po udalosti dva presuny bez udalosti */
static void test_pause(void)
{
    /* @BEGIN */
    GameState gs;

    setup_test_game(&gs);
    gs.event_pause = EVENT_PAUSE;
    run_random_event(&gs);
    run_random_event(&gs);
    CHECK(gs.event_pause == 0 && gs.events == 0, "po udalosti su 2 presuny bez udalosti");
    /* @END */
}

/* @TASK matej 6 test_earthquake: zemetrasenie zmeni vozidlo aj oblast */
static void test_earthquake(void)
{
    /* @BEGIN */
    GameState gs;
    unsigned int seed;
    int connected = 1, blocked_once = 0;

    setup_test_game(&gs);                  /* testovacia mapa je strom: kazda cesta je jedina */
    init_random(10);
    earthquake(&gs);
    CHECK(gs.vehicle.condition >= 80 && gs.vehicle.condition <= 92,
          "Scenar 6: zemetrasenie poskodi vozidlo o 8 az 20 %");
    CHECK(count_blocked(&gs) == 0 && sum_states(&gs) == 3 + 1,   /* na zaciatku 0+2+1+0 */
          "Scenar 10: ked sa cesta zablokovat neda, zhorsi sa stav jedneho miesta");
    CHECK(gs.locations[0].state == SAFE, "zakladna sa nezhorsi");
    for (seed = 1; seed <= 100; seed++) {
        memset(&gs, 0, sizeof gs);
        init_random(seed);
        init_map(&gs);
        earthquake(&gs);
        connected = connected && map_is_connected(&gs);
        blocked_once = blocked_once || count_blocked(&gs) == 2;
    }
    CHECK(blocked_once, "Scenar 10: na mape so sluckami sa cesta zablokuje (v oboch smeroch)");
    CHECK(connected, "po zemetraseni je mapa vzdy suvisla, tim nezostane odrezany");
    /* @END */
}

static void test_landslide(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 1;
    gs.previous = 0;
    set_input("3\n");
    landslide(&gs);
    CHECK(gs.current == 0 && gs.vehicle.fuel == 96 && gs.steps == 1, "zosuv, vratit sa: 4 paliva, spat na zakladnu");

    setup_test_game(&gs);
    gs.current = 1;
    gs.vehicle.fuel = 3;
    set_input("1\n3\n");
    landslide(&gs);
    CHECK(gs.current == 0 && gs.vehicle.fuel == 3 && gs.team.strength == 90,
          "zosuv bez paliva: obist sa neda, navrat pesky (-10 % sil)");

    setup_test_game(&gs);
    gs.current = 1;
    init_random(1);
    set_input("2\n");
    landslide(&gs);
    CHECK(gs.team.strength == 90 && gs.steps == 2, "zosuv, odstranit: -10 % sil, 2 kroky");

    setup_test_game(&gs);
    gs.current = 1;
    init_random(1);
    set_input("1\n");
    landslide(&gs);
    CHECK(gs.vehicle.fuel == 94 && (gs.current == 1 ? gs.vehicle.condition == 96 : gs.vehicle.condition == 88),
          "zosuv, obist: 6 paliva, -4 % (pri neuspechu dalsich -8 % a navrat)");
}

static void test_engine(void)
{
    GameState gs;

    setup_test_game(&gs);
    set_input("2\n");
    engine_failure(&gs);
    CHECK(gs.vehicle.broken && gs.vehicle.condition >= 85 && gs.vehicle.condition <= 95,
          "Scenar 6: porucha motora - vozidlo nejde, stav -5 az -15 %");
    setup_test_game(&gs);
    gs.vehicle.condition = 3;
    set_input("3\n");
    engine_failure(&gs);
    CHECK(gs.vehicle.condition == 1 && gs.result == ABORTED, "porucha necha aspon 1 %, volba 3 vypravu prerusi");
}

int main(void)
{
    test_pause();
    test_earthquake();
    test_landslide();
    test_engine();
    return TEST_SUMMARY();
}

/*
 * Subor:     test_events.c
 * Ucel:      testy nahodnych udalosti: vyber, odpocet, zemetrasenie, zosuv, motor
 * Vlastnik:  Matej
 * Tyzden:    6
 */
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "events.h"
#include "event_landslide.h"
#include "event_engine.h"
#include "test_helpers.h"

/* @TASK matej test_cooldown: test odpoctu po udalosti */
static void test_cooldown(void)
{
    /* @BEGIN */
    GameState gs;

    setup_test_game(&gs);
    gs.event_cooldown = EVENT_COOLDOWN;
    CHECK(!event_should_happen(&gs) && gs.event_cooldown == 1, "1. presun po udalosti: bez udalosti");
    CHECK(!event_should_happen(&gs) && gs.event_cooldown == 0, "2. presun po udalosti: bez udalosti");
    /* @END */
}

static void test_pick_event(void)
{
    GameState gs;
    int i, counts[4] = { 0, 0, 0, 0 }, engine_when_broken = 0;

    setup_test_game(&gs);
    init_random(21);
    for (i = 0; i < 3000; i++) {
        counts[pick_event(&gs)]++;
    }
    CHECK(counts[EVENT_LANDSLIDE] > 1000 && counts[EVENT_LANDSLIDE] < 1400,
          "zosuv padne priblizne v 40 % pripadov");
    CHECK(counts[EVENT_EARTHQUAKE] > 600 && counts[EVENT_EARTHQUAKE] < 900,
          "zemetrasenie padne priblizne v 25 % pripadov");
    CHECK(counts[EVENT_ENGINE] > 900 && counts[EVENT_ENGINE] < 1200,
          "porucha motora padne priblizne v 35 % pripadov");
    gs.vehicle.broken = 1;
    for (i = 0; i < 1000; i++) {
        if (pick_event(&gs) == EVENT_ENGINE) {
            engine_when_broken = 1;
        }
    }
    CHECK(!engine_when_broken, "porucha motora nenastane, ked je vozidlo uz pokazene");
}

/* @TASK matej test_earthquake: testy zemetrasenia */
static void test_earthquake(void)
{
    /* @BEGIN */
    GameState gs;
    int loc = -1, dir = -1, damage, other;
    unsigned int seed;
    int worsened = 0, base_changed = 0;

    setup_test_game(&gs);
    init_random(8);
    damage = quake_damage_vehicle(&gs);
    CHECK(damage >= 8 && damage <= 20 && gs.vehicle.condition == 100 - damage,
          "zemetrasenie poskodi vozidlo o 8 az 20 %");
    CHECK(quake_block_road(&gs, &loc, &dir), "zemetrasenie zablokuje cestu");
    other = gs.locations[loc].neighbors[dir];
    CHECK(gs.locations[loc].blocked[dir]
          && gs.locations[other].blocked[opposite_direction((Direction)dir)],
          "zablokovana cesta je neprejazdna v oboch smeroch");
    while (quake_block_road(&gs, &loc, &dir)) {
    }
    CHECK(!quake_block_road(&gs, &loc, &dir), "ked je vsetko zablokovane, nic sa nestane");
    for (seed = 1; seed <= 50; seed++) {
        setup_test_game(&gs);
        init_random(seed);
        if (quake_worsen_location(&gs) != NO_LOCATION) {
            worsened = 1;
        }
        base_changed = base_changed || gs.locations[0].state != STATE_SAFE;
    }
    CHECK(worsened, "zemetrasenie niekedy zhorsi stav lokacie");
    CHECK(!base_changed, "zakladna sa nikdy nezhorsi");
    setup_test_game(&gs);
    gs.locations[1].state = STATE_SAFE;
    gs.locations[1].hazard = HAZARD_NONE;
    for (seed = 1; seed <= 200 && gs.locations[1].state == STATE_SAFE; seed++) {
        init_random(seed);
        quake_worsen_location(&gs);
    }
    CHECK(gs.locations[1].state == STATE_DAMAGED && gs.locations[1].hazard != HAZARD_NONE,
          "bezpecna lokacia sa zhorsi na poskodenu a dostane nebezpecenstvo");
    /* @END */
}

static void test_engine(void)
{
    GameState gs;
    int damage;

    setup_test_game(&gs);
    init_random(2);
    damage = engine_failure_start(&gs);
    CHECK(gs.vehicle.broken, "porucha motora: vozidlo nejde");
    CHECK(damage >= 5 && damage <= 15 && gs.vehicle.condition == 100 - damage,
          "porucha motora: stav -5 az -15 %");
    gs.vehicle.condition = 3;
    engine_failure_start(&gs);
    CHECK(gs.vehicle.condition == 1, "porucha motora vozidlo neznici, zostane aspon 1 %");
}

static void test_landslide(void)
{
    GameState gs;
    unsigned int seed;
    int ok_seen = 0, fail_seen = 0, clear_ok = 0, clear_fail = 0;

    for (seed = 1; seed <= 60; seed++) {
        setup_test_game(&gs);
        gs.current = 1;
        gs.previous = 0;
        init_random(seed);
        if (landslide_detour(&gs)) {
            ok_seen = ok_seen || (gs.current == 1 && gs.vehicle.condition == 96
                                  && gs.vehicle.fuel == 94 && gs.stats.crises == 1);
        } else {
            fail_seen = fail_seen || (gs.current == 0 && gs.vehicle.condition == 88);
        }
        setup_test_game(&gs);
        init_random(seed);
        if (clear_obstacle(&gs)) {
            clear_ok = clear_ok || (gs.team.strength == 90 && gs.stats.steps == 2);
        } else {
            clear_fail = clear_fail || (gs.team.strength == 90 && gs.stats.crises == 0);
        }
    }
    CHECK(ok_seen, "obchadzka: 6 paliva, -4 % vozidla, tim zostava, zvladnuta kriza");
    CHECK(fail_seen, "neuspesna obchadzka: dalsich -8 % a navrat spat");
    CHECK(clear_ok, "odstranenie prekazky: -10 % sil, 2 kroky");
    CHECK(clear_fail, "neuspesne odstranenie: sily sa minu, kriza nezvladnuta");

    setup_test_game(&gs);
    gs.current = 1;
    gs.previous = 0;
    landslide_retreat(&gs);
    CHECK(gs.current == 0 && gs.vehicle.fuel == 96 && gs.stats.steps == 1,
          "navrat vozidlom: 4 paliva, 1 krok");
    setup_test_game(&gs);
    gs.current = 1;
    gs.vehicle.fuel = 2;
    CHECK(!can_detour(&gs), "s 2 palivami sa zosuv obist neda");
    landslide_retreat(&gs);
    CHECK(gs.current == 0 && gs.vehicle.fuel == 2 && gs.team.strength == 90,
          "navrat bez paliva: pesky, -10 % sil");
}

int main(void)
{
    test_cooldown();
    test_pick_event();
    test_earthquake();
    test_engine();
    test_landslide();
    return TEST_SUMMARY();
}

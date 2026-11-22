/*
 * Subor:     test_team.c
 * Ucel:      testy paliva, opotrebenia, zasob, opravy a konca hry
 * Vlastnik:  Matej
 * Tyzden:    4 - 5
 */
#include "test.h"
#include "utils.h"
#include "team.h"

static void test_fuel_and_wear(void)
{
    Location loc = { "Test", TERRAIN_FOREST, SAFE, HAZARD_NONE, 0, 0,
                     { -1, -1, -1, -1 }, { 0, 0, 0, 0 }, 0, 0 };
    int i, w, wear_ok = 1;

    CHECK(fuel_cost(&loc) == 8, "palivo: bezpecny les 8");
    loc.terrain = TERRAIN_BASE;
    CHECK(fuel_cost(&loc) == 5, "palivo: zakladna 5");
    loc.terrain = TERRAIN_MOUNTAIN;
    loc.state = DANGEROUS;
    loc.hazard = HAZARD_LANDSLIDE;
    CHECK(fuel_cost(&loc) == 12 + 4 + 2, "palivo: nebezpecne hory so zosuvom 12 + 4 + 2");
    loc.terrain = TERRAIN_VILLAGE;
    loc.state = DAMAGED;
    loc.hazard = HAZARD_NONE;
    CHECK(fuel_cost(&loc) == 6 + 2, "palivo: poskodena dedina 6 + 2");
    loc.terrain = TERRAIN_RIVER;
    loc.state = DANGEROUS;
    loc.hazard = HAZARD_BROKEN_ROAD;
    init_random(9);
    for (i = 0; i < 100; i++) {
        w = wear_cost(&loc);
        wear_ok = wear_ok && (w == 6 || w == 7);
    }
    CHECK(wear_ok, "opotrebenie: nebezpecna rieka s poskodenou cestou 3 + 2 + 1 + (0 az 1)");
}

static void test_can_drive(void)
{
    Vehicle v = { 50, 80, 0 };

    CHECK(vehicle_can_drive(&v, 50) && !vehicle_can_drive(&v, 51), "s 50 palivom ide cesta za 50, nie za 51");
    v.broken = 1;
    CHECK(!vehicle_can_drive(&v, 5), "pokazene vozidlo nejde");
    v.broken = 0;
    v.condition = 0;
    CHECK(!vehicle_can_drive(&v, 5), "vozidlo na 0 % nejde");
}

static void test_supplies(void)
{
    GameState gs;

    setup_test_game(&gs);
    advance_turn(&gs, 1);
    CHECK(gs.steps == 1 && gs.team.water == 19 && gs.team.food == 10, "1. krok: voda -1, jedlo bez zmeny");
    advance_turn(&gs, 1);
    CHECK(gs.team.water == 18 && gs.team.food == 9 && gs.team.strength == 100,
          "2. krok: jedlo -1 (kazdy druhy krok), sily bez zmeny");
    gs.team.water = 0;
    advance_turn(&gs, 1);
    CHECK(gs.team.water == 0 && gs.team.strength == 80, "bez vody: voda neklesne pod 0, sily -20 %");
    gs.team.strength = 15;
    advance_turn(&gs, 1);
    CHECK(gs.team.strength == 0, "sily neklesnu pod 0");
}

static void test_repair(void)
{
    GameState gs;
    unsigned int seed;
    int ok_seen = 0, fail_seen = 0;

    setup_test_game(&gs);
    CHECK(!repair_vehicle(&gs) && gs.team.repair_kit == 10 && gs.steps == 0,
          "vozidlo na 100 % netreba opravit, nic to nestoji");
    gs.vehicle.condition = 60;
    CHECK(repair_vehicle(&gs) && gs.vehicle.condition == 80 && gs.team.repair_kit == 7 && gs.steps == 1,
          "Scenar 7: oprava +20 %, minie 3 materialu, 1 krok");
    gs.vehicle.condition = 95;
    repair_vehicle(&gs);
    CHECK(gs.vehicle.condition == 100, "stav po oprave najviac 100 %");
    gs.vehicle.condition = 50;
    gs.team.repair_kit = 2;
    CHECK(!repair_vehicle(&gs) && gs.vehicle.condition == 50, "bez materialu sa opravit neda");
    for (seed = 1; seed <= 50; seed++) {
        setup_test_game(&gs);
        gs.vehicle.broken = 1;
        init_random(seed);
        if (repair_vehicle(&gs)) {
            ok_seen = ok_seen || !gs.vehicle.broken;
        } else {
            fail_seen = fail_seen || (gs.vehicle.broken && gs.team.repair_kit == 7);
        }
    }
    CHECK(ok_seen && fail_seen, "pokazene vozidlo: oprava sa niekedy podari, inak material aj tak minie");
}

/* @TASK matej 5 test_game_over: testy vysledkov hry */
static void test_game_over(void)
{
    /* @BEGIN */
    GameState gs;

    setup_test_game(&gs);
    CHECK(check_game_over(&gs) == RUNNING, "na zakladni bez zachranenych hra pokracuje");
    gs.rescued = 1;
    gs.team.strength = 0;
    CHECK(check_game_over(&gs) == SUCCESS, "Scenar 12: na zakladni so zachranenym je uspech (ma prednost)");
    gs.current = 1;
    CHECK(check_game_over(&gs) == EXHAUSTED, "mimo zakladne so silami 0 %: vycerpany tim");
    setup_test_game(&gs);
    gs.result = ABORTED;
    CHECK(check_game_over(&gs) == ABORTED, "prerusena vyprava");
    setup_test_game(&gs);
    gs.steps = MAX_STEPS + 1;
    CHECK(check_game_over(&gs) == TIME_LIMIT, "viac ako 200 krokov: casovy limit");
    setup_test_game(&gs);
    gs.current = 1;
    gs.vehicle.fuel = 0;
    gs.team.strength = 10;
    CHECK(check_game_over(&gs) == STUCK, "Scenar 13: bez paliva a bez sil tim nemoze pokracovat");
    gs.team.strength = 11;
    CHECK(check_game_over(&gs) == RUNNING, "so silami 11 % moze tim ist pesky");
    gs.team.strength = 10;
    gs.vehicle.broken = 1;
    CHECK(check_game_over(&gs) == RUNNING, "pokazene vozidlo s materialom sa da opravit");
    /* @END */
}

int main(void)
{
    test_fuel_and_wear();
    test_can_drive();
    test_supplies();
    test_repair();
    test_game_over();
    return TEST_SUMMARY();
}

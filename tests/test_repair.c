/*
 * Subor:     test_repair.c
 * Ucel:      testy opravy vozidla
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "repair.h"
#include "test_helpers.h"

static void test_normal_repair(void)
{
    GameState gs;

    setup_test_game(&gs);
    CHECK(repair_vehicle(&gs) == REPAIR_NOT_NEEDED, "vozidlo na 100 % netreba opravit");
    CHECK(gs.team.repair_kit == START_REPAIR_KIT && gs.stats.steps == 0,
          "zbytocna oprava nic nestoji a nie je krok");
    gs.vehicle.condition = 70;
    CHECK(repair_vehicle(&gs) == REPAIR_OK, "oprava poskodeneho vozidla sa podari");
    CHECK(gs.vehicle.condition == 90, "oprava vrati 20 % (70 -> 90)");
    CHECK(gs.team.repair_kit == START_REPAIR_KIT - 3, "oprava stoji 3 materialu");
    CHECK(gs.stats.steps == 1, "oprava je jeden krok");
    repair_vehicle(&gs);
    CHECK(gs.vehicle.condition == 100, "stav po oprave najviac 100 %");
}

static void test_no_kit(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.vehicle.condition = 50;
    gs.team.repair_kit = 2;
    CHECK(repair_vehicle(&gs) == REPAIR_NO_KIT, "bez materialu sa oprava neda");
    CHECK(gs.vehicle.condition == 50 && gs.team.repair_kit == 2, "bez materialu sa nic nezmeni");
}

/* Pokazene vozidlo: hladame seed s uspechom aj s neuspechom (sanca 75 %). */
static void test_broken_repair(void)
{
    GameState gs;
    unsigned int seed;
    int seen_ok = 0, seen_fail = 0, kit_ok = 1;
    RepairResult r;

    for (seed = 1; seed <= 100; seed++) {
        setup_test_game(&gs);
        gs.vehicle.broken = 1;
        gs.vehicle.condition = 60;
        init_random(seed);
        r = repair_vehicle(&gs);
        kit_ok = kit_ok && gs.team.repair_kit == START_REPAIR_KIT - 3;
        if (r == REPAIR_OK && !gs.vehicle.broken && gs.vehicle.condition == 80) {
            seen_ok = 1;
        }
        if (r == REPAIR_FAILED && gs.vehicle.broken && gs.vehicle.condition == 60) {
            seen_fail = 1;
        }
    }
    CHECK(seen_ok, "pokazene vozidlo sa niekedy podari opravit (motor ide, +20 %)");
    CHECK(seen_fail, "oprava pokazeneho vozidla niekedy zlyha (motor stale nejde)");
    CHECK(kit_ok, "material sa minie aj pri neuspechu");
}

int main(void)
{
    test_normal_repair();
    test_no_kit();
    test_broken_repair();
    return TEST_SUMMARY();
}

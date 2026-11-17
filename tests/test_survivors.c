/*
 * Subor:     test_survivors.c
 * Ucel:      testy zachrany prezivsich
 * Vlastnik:  Matej
 * Tyzden:    5
 */
#include "test_framework.h"
#include "rescue.h"
#include "survivors.h"
#include "test_helpers.h"

static void test_treatable(void)
{
    CHECK(treatable_injured(3, 15) == 3, "material staci na vsetkych zranenych");
    CHECK(treatable_injured(3, 5) == 2, "5 materialu staci na 2 zranenych");
    CHECK(treatable_injured(2, 1) == 0, "1 material nestaci na nikoho");
}

static void test_rescue_all(void)
{
    GameState gs;
    int rescued;

    setup_test_game(&gs);
    gs.current = 1;                          /* Les: 3 ludia, 1 zraneny */
    rescued = rescue_survivors(&gs);
    CHECK(rescued == 3, "zachrania sa vsetci 3");
    CHECK(gs.stats.rescued == 3, "pocet zachranenych sa zvysi");
    CHECK(gs.team.medkit == START_MEDKIT - 2, "zraneny stoji 2 zdravotnickeho materialu");
    CHECK(gs.locations[1].survivors == 0 && gs.locations[1].injured == 0, "na mieste nikto nezostal");
    CHECK(gs.stats.steps == 1, "zachrana je jeden krok");
}

static void test_rescue_partial(void)
{
    GameState gs;
    int rescued;

    setup_test_game(&gs);
    gs.current = 2;                          /* Dedina: 2 ludia, obaja zraneni */
    gs.team.medkit = 3;
    rescued = rescue_survivors(&gs);
    CHECK(rescued == 1, "material staci iba na jedneho zraneneho");
    CHECK(gs.team.medkit == 1, "minuli sa 2 materialu, zostal 1");
    CHECK(gs.locations[2].survivors == 1 && gs.locations[2].injured == 1,
          "druhy zraneny zostava na mieste");
    gs.team.medkit = 0;
    rescued = rescue_survivors(&gs);
    CHECK(rescued == 0 && gs.stats.steps == 1, "bez materialu sa zraneny nezachrani a nie je to krok");
}

int main(void)
{
    test_treatable();
    test_rescue_all();
    test_rescue_partial();
    return TEST_SUMMARY();
}

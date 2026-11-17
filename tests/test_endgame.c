/*
 * Subor:     test_endgame.c
 * Ucel:      testy podmienok konca hry
 * Vlastnik:  Matej
 * Tyzden:    5
 */
#include "test_framework.h"
#include "rescue.h"
#include "endgame.h"
#include "test_helpers.h"

static void test_success(void)
{
    GameState gs;

    setup_test_game(&gs);
    CHECK(check_game_over(&gs) == RESULT_RUNNING, "na zakladni bez zachranenych hra pokracuje");
    gs.stats.rescued = 1;
    CHECK(check_game_over(&gs) == RESULT_SUCCESS, "na zakladni so zachranenym: uspech");
    gs.team.strength = 0;
    gs.vehicle.condition = 0;
    CHECK(check_game_over(&gs) == RESULT_SUCCESS, "uspech ma prednost pred neuspechmi");
    gs.current = 1;
    CHECK(check_game_over(&gs) != RESULT_SUCCESS, "mimo zakladne to nie je uspech");
}

/* @TASK matej test_failures: testy dovodov neuspechu */
static void test_failures(void)
{
    /* @BEGIN */
    GameState gs;

    setup_test_game(&gs);
    gs.result = RESULT_ABORTED;
    CHECK(check_game_over(&gs) == RESULT_ABORTED, "prerusena vyprava");
    setup_test_game(&gs);
    gs.vehicle.condition = 0;
    CHECK(check_game_over(&gs) == RESULT_VEHICLE_DESTROYED, "stav vozidla 0 %: znicene vozidlo");
    setup_test_game(&gs);
    gs.team.strength = 0;
    CHECK(check_game_over(&gs) == RESULT_EXHAUSTED, "sily 0 %: vycerpany tim");
    setup_test_game(&gs);
    gs.stats.steps = MAX_STEPS + 1;
    CHECK(check_game_over(&gs) == RESULT_TIME_LIMIT, "viac ako 200 krokov: casovy limit");
    /* @END */
}

/* @TASK matej test_stuck: testy uviaznutia a nedostatku paliva */
static void test_stuck(void)
{
    /* @BEGIN */
    GameState gs;

    setup_test_game(&gs);
    gs.current = 1;                          /* Les: cesty na zakladnu a na vrch */
    gs.vehicle.fuel = 0;
    gs.team.strength = 10;
    CHECK(!team_can_continue(&gs), "bez paliva a so silami 10 % sa neda pokracovat");
    CHECK(check_game_over(&gs) == RESULT_NO_FUEL, "vozidlo ide, ale nema palivo: doslo palivo");
    gs.team.strength = 11;
    CHECK(check_game_over(&gs) == RESULT_RUNNING, "so silami 11 % moze tim ist pesky");
    setup_test_game(&gs);
    gs.current = 1;
    gs.vehicle.broken = 1;
    gs.team.repair_kit = 0;
    gs.team.strength = 5;
    CHECK(check_game_over(&gs) == RESULT_STUCK, "pokazene vozidlo, bez materialu, bez sil: uviaznutie");
    gs.team.repair_kit = 3;
    CHECK(check_game_over(&gs) == RESULT_RUNNING, "s materialom sa da vozidlo opravit a pokracovat");
    /* @END */
}

static void test_blocked_roads(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 3;                          /* Vrch: jedina cesta na juh do lesa */
    gs.locations[3].blocked[DIR_SOUTH] = 1;
    gs.team.strength = 30;
    CHECK(can_leave_by(&gs, DIR_SOUTH), "zablokovanu cestu sa da odstranit, ak su sily");
    CHECK(!can_leave_by(&gs, DIR_NORTH), "neexistujucou cestou sa odist neda");
    gs.team.strength = 10;
    CHECK(check_game_over(&gs) == RESULT_STUCK, "jedina cesta zablokovana a malo sil: uviaznutie");
}

int main(void)
{
    test_success();
    test_failures();
    test_stuck();
    test_blocked_roads();
    return TEST_SUMMARY();
}

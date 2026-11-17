/*
 * Subor:     test_supplies.c
 * Ucel:      testy vody, jedla, sil a krokov
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#include "test_framework.h"
#include "rescue.h"
#include "supplies.h"
#include "test_helpers.h"

static void test_one_step(void)
{
    GameState gs;

    setup_test_game(&gs);
    advance_one_step(&gs);
    CHECK(gs.stats.steps == 1, "krok: pocet krokov +1");
    CHECK(gs.team.water == START_WATER - 1, "krok: voda -1");
    CHECK(gs.team.food == START_FOOD, "krok 1: jedlo sa nemeni");
    advance_one_step(&gs);
    CHECK(gs.team.food == START_FOOD - 1, "krok 2: jedlo -1 (kazdy druhy krok)");
    CHECK(gs.team.strength == START_STRENGTH, "so zasobami sily neklesaju");
}

static void test_hunger(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.team.water = 0;
    advance_one_step(&gs);
    CHECK(gs.team.water == 0, "voda neklesne pod 0");
    CHECK(gs.team.strength == START_STRENGTH - 20, "bez vody tim straca 20 % sil za krok");
    gs.team.water = 10;
    gs.team.food = 0;
    gs.team.strength = 15;
    advance_one_step(&gs);
    CHECK(gs.team.food == 0, "jedlo neklesne pod 0");
    CHECK(gs.team.strength == 0, "bez jedla sily klesnu, najmenej na 0");
}

static void test_turn_and_warning(void)
{
    GameState gs;

    setup_test_game(&gs);
    game_advance_turn(&gs, 2);
    CHECK(gs.stats.steps == 2 && gs.team.water == START_WATER - 2,
          "game_advance_turn(2): 2 kroky, voda -2");
    CHECK(supply_is_low(5), "zasoba 5 je nizka");
    CHECK(!supply_is_low(6), "zasoba 6 nie je nizka");
    lose_strength(&gs.team, 150);
    CHECK(gs.team.strength == 0, "lose_strength: sily neklesnu pod 0");
}

int main(void)
{
    test_one_step();
    test_hunger();
    test_turn_and_warning();
    return TEST_SUMMARY();
}

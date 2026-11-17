/*
 * Subor:     test_movement.c
 * Ucel:      testy zaciatku hry a presunu
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#include <string.h>
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "movement.h"
#include "test_helpers.h"

static void test_init_game(void)
{
    GameState gs;

    init_random(10);
    init_game(&gs, 10);
    CHECK(gs.vehicle.fuel == 100 && gs.team.water == 20 && gs.team.food == 10
          && gs.team.medkit == 15 && gs.team.repair_kit == 10,
          "zaciatok: palivo 100, voda 20, jedlo 10, zdrav. material 15, opr. material 10");
    CHECK(gs.vehicle.condition == 100 && gs.team.strength == 100 && !gs.vehicle.broken,
          "zaciatok: vozidlo 100 %, sily 100 %, motor ide");
    CHECK(gs.current == BASE_INDEX && gs.result == RESULT_RUNNING && gs.seed == 10,
          "zaciatok: tim na zakladni, hra bezi, seed ulozeny");
}

static void test_rejected_moves(void)
{
    GameState gs, before;

    setup_test_game(&gs);
    before = gs;
    CHECK(game_move(&gs, DIR_SOUTH) == MOVE_NO_ROAD, "neexistujuci smer sa odmietne");
    CHECK(memcmp(&gs, &before, sizeof gs) == 0, "odmietnuty presun nic nezmeni");
    gs.locations[0].blocked[DIR_NORTH] = 1;
    before = gs;
    CHECK(game_move(&gs, DIR_NORTH) == MOVE_BLOCKED, "zablokovany smer sa odmietne");
    CHECK(memcmp(&gs, &before, sizeof gs) == 0, "zablokovany presun nic nezmeni");
    gs.locations[0].blocked[DIR_NORTH] = 0;
    gs.vehicle.broken = 1;
    gs.team.strength = WALK_STRENGTH_COST;
    before = gs;
    CHECK(game_move(&gs, DIR_NORTH) == MOVE_TOO_WEAK, "pokazene vozidlo a slaby tim: presun nejde");
    CHECK(memcmp(&gs, &before, sizeof gs) == 0, "nemozny presun nic nezmeni");
}

static void test_drive(void)
{
    GameState gs;

    setup_test_game(&gs);
    init_random(4);
    CHECK(game_move(&gs, DIR_NORTH) == MOVE_DROVE, "presun vozidlom do lesa");
    CHECK(gs.current == 1 && gs.previous == 0, "tim je v lese, prisiel zo zakladne");
    CHECK(gs.vehicle.fuel == 100 - 8, "les stoji 8 paliva");
    CHECK(gs.vehicle.condition == 98 || gs.vehicle.condition == 97, "les opotrebuje 2-3 %");
    CHECK(gs.stats.steps == 1, "presun vozidlom je 1 krok");
}

static void test_walk(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.vehicle.broken = 1;
    CHECK(game_move(&gs, DIR_EAST) == MOVE_WALKED, "pokazene vozidlo: tim ide pesky");
    CHECK(gs.vehicle.fuel == 100 && gs.team.strength == 90 && gs.stats.steps == 2,
          "chodza: bez paliva, -10 % sil, 2 kroky");
    setup_test_game(&gs);
    gs.vehicle.fuel = 0;
    CHECK(game_move(&gs, DIR_EAST) == MOVE_WALKED, "bez paliva tim ide pesky (scenar 8)");
    CHECK(gs.vehicle.fuel == 0, "palivo neklesne pod 0");
}

static void test_hazard_and_return(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 3;                           /* Vrch: poziar */
    CHECK(apply_arrival_hazard(&gs) == HAZARD_FIRE_STRENGTH && gs.team.strength == 95,
          "poziar pri prichode uberie 5 % sil");
    gs.current = 1;
    CHECK(apply_arrival_hazard(&gs) == 0 && gs.team.strength == 95, "bez poziaru sa sily nemenia");
    gs.current = 1;
    gs.previous = 0;
    return_to_previous(&gs);
    CHECK(gs.current == 0 && gs.previous == 1, "navrat na predchadzajucu lokaciu");
}

int main(void)
{
    test_init_game();
    test_rejected_moves();
    test_drive();
    test_walk();
    test_hazard_and_return();
    return TEST_SUMMARY();
}

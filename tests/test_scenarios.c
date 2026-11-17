/*
 * Subor:     test_scenarios.c
 * Ucel:      13 testovacich scenarov zo zadania a vsetky konce hry
 * Vlastnik:  Matej
 * Tyzden:    7
 *
 * Scenare 2-8 a 10 sa testuju priamo cez funkcie s pevnou testovacou mapou.
 * Scenare 1, 9, 11, 12, 13 spustia skutocnu hru (./rescue) so seedom
 * a vstupom zo suboru tests/inputs/scenar_XX.txt. Spusta sa z korena projektu.
 */
#include <stdio.h>
#include <string.h>
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "movement.h"
#include "vehicle.h"
#include "repair.h"
#include "survivors.h"
#include "events.h"
#include "event_engine.h"
#include "test_helpers.h"

#define OUT_DIR "tests/out/"

static int count_blocked_roads(const GameState *gs)
{
    int i, d, count = 0;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < NUM_DIRECTIONS; d++) {
            count += gs->locations[i].blocked[d];
        }
    }
    return count;
}

static void scenario_01(void)
{
    run_game_with_input(42, "tests/inputs/scenar_01.txt", OUT_DIR "scenar_01.txt");
    CHECK(file_contains(OUT_DIR "scenar_01.txt", "Seed: 42")
          && file_contains(OUT_DIR "scenar_01.txt", "Palivo: 100 | Voda: 20 | Jedlo: 10")
          && file_contains(OUT_DIR "scenar_01.txt", "Dostupne smery"),
          "Scenar 1: spustenie vytvori vypravu a zobrazi zakladny stav");
}

static void scenario_02(void)
{
    GameState gs;

    setup_test_game(&gs);
    CHECK(game_move(&gs, DIR_NORTH) == MOVE_DROVE && gs.current == 1 && gs.vehicle.fuel < START_FUEL,
          "Scenar 2: dostupny smer - tim sa presunie a ubudne palivo");
}

static void scenario_03(void)
{
    GameState gs, before;

    setup_test_game(&gs);
    before = gs;
    CHECK(game_move(&gs, DIR_SOUTH) == MOVE_NO_ROAD && memcmp(&gs, &before, sizeof gs) == 0,
          "Scenar 3: neexistujuca cesta - presun sa odmietne, nic sa nezmeni");
}

static void scenario_04(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 1;
    if (freopen("tests/inputs/scenar_04.txt", "r", stdin) == NULL) {
        CHECK(0, "Scenar 4: vstupny subor chyba");
        return;
    }
    handle_survivors(&gs);
    CHECK(gs.stats.rescued == 3 && gs.team.medkit == START_MEDKIT - 2,
          "Scenar 4: pomoc prezivsim - zachraneni +3, zdravotnicky material -2");
}

static void scenario_05(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 1;
    if (freopen("tests/inputs/scenar_05.txt", "r", stdin) == NULL) {
        CHECK(0, "Scenar 5: vstupny subor chyba");
        return;
    }
    handle_survivors(&gs);
    CHECK(gs.stats.rescued == 0 && gs.locations[1].survivors == 3 && gs.team.medkit == START_MEDKIT,
          "Scenar 5: pokracovat dalej - ludia sa nezapocitaju a zostanu na mieste");
}

static void scenario_06(void)
{
    GameState gs;

    setup_test_game(&gs);
    init_random(6);
    quake_damage_vehicle(&gs);
    CHECK(gs.vehicle.condition < START_CONDITION, "Scenar 6: zemetrasenie znizi technicky stav vozidla");
    setup_test_game(&gs);
    engine_failure_start(&gs);
    CHECK(gs.vehicle.condition < START_CONDITION && gs.vehicle.broken,
          "Scenar 6: porucha motora znizi stav vozidla a vozidlo nejde");
}

static void scenario_07(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.vehicle.condition = 60;
    CHECK(repair_vehicle(&gs) == REPAIR_OK && gs.vehicle.condition == 80
          && gs.team.repair_kit == START_REPAIR_KIT - REPAIR_COST,
          "Scenar 7: oprava zlepsi stav vozidla a spotrebuje opravarensky material");
}

static void scenario_08(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.vehicle.fuel = 0;
    CHECK(!vehicle_can_drive(&gs.vehicle, 1) && game_move(&gs, DIR_NORTH) == MOVE_WALKED
          && gs.vehicle.fuel == 0,
          "Scenar 8: palivo na nule - vozidlo sa neda pouzit, tim moze ist iba pesky");
}

/* @TASK matej scenario_09: scenar 9: rovnaky seed, rovnaky priebeh */
static void scenario_09(void)
{
    /* @BEGIN */
    run_game_with_input(159, "tests/inputs/scenar_09.txt", OUT_DIR "scenar_09_a.txt");
    run_game_with_input(159, "tests/inputs/scenar_09.txt", OUT_DIR "scenar_09_b.txt");
    run_game_with_input(160, "tests/inputs/scenar_09.txt", OUT_DIR "scenar_09_c.txt");
    CHECK(files_equal(OUT_DIR "scenar_09_a.txt", OUT_DIR "scenar_09_b.txt")
          && file_contains(OUT_DIR "scenar_09_a.txt", "!!! Zosuv pody"),
          "Scenar 9: rovnaky seed a vstup daju rovnaky priebeh aj udalosti");
    CHECK(!files_equal(OUT_DIR "scenar_09_a.txt", OUT_DIR "scenar_09_c.txt"),
          "Scenar 9: iny seed da iny priebeh");
    /* @END */
}

static void scenario_10(void)
{
    GameState gs;

    setup_test_game(&gs);
    init_random(10);
    handle_earthquake(&gs);
    CHECK(count_blocked_roads(&gs) == 2 && gs.vehicle.condition < START_CONDITION,
          "Scenar 10: zemetrasenie zablokuje cestu (oba smery) a poskodi vozidlo");
}

static void scenario_11(void)
{
    run_game_with_input(42, "tests/inputs/scenar_11.txt", OUT_DIR "scenar_11.txt");
    CHECK(file_contains(OUT_DIR "scenar_11.txt", "Neplatna volba, zadaj cislo 1-6.")
          && file_contains(OUT_DIR "scenar_11.txt", "Vysledok: PRERUSENIE"),
          "Scenar 11: neplatny vstup - program nespadne a vyzve na nove zadanie");
}

/* @TASK matej scenario_12: scenar 12: uspesny navrat */
static void scenario_12(void)
{
    /* @BEGIN */
    run_game_with_input(337, "tests/inputs/scenar_12.txt", OUT_DIR "scenar_12.txt");
    CHECK(file_contains(OUT_DIR "scenar_12.txt", "Vysledok: USPECH")
          && file_contains(OUT_DIR "scenar_12.txt", "ZAVERECNE HODNOTENIE")
          && file_contains(OUT_DIR "scenar_12.txt", "Zachraneni:"),
          "Scenar 12: zachrana a navrat na zakladnu - koniec a vysledne statistiky");
    /* @END */
}

/* @TASK matej scenario_13: scenar 13: tim strati moznost pokracovat */
static void scenario_13(void)
{
    /* @BEGIN */
    run_game_with_input(176, "tests/inputs/scenar_13.txt", OUT_DIR "scenar_13.txt");
    CHECK(file_contains(OUT_DIR "scenar_13.txt", "Vysledok: NEUSPECH")
          && file_contains(OUT_DIR "scenar_13.txt", "Dovod: Tim uviazol"),
          "Scenar 13: tim strati moznost pokracovat - neuspech aj s dovodom");
    /* @END */
}

/* Kazdy dosiahnutelny koniec hry so seedom a vstupom (zoznam v docs/testy.md). */
static void check_ending(unsigned int seed, const char *name, const char *expected)
{
    char input[128], output[128], desc[160];

    sprintf(input, "tests/inputs/%s.txt", name);
    sprintf(output, OUT_DIR "%s.txt", name);
    sprintf(desc, "Koniec hry %s (seed %u): %s", name, seed, expected);
    run_game_with_input(seed, input, output);
    CHECK(file_contains(output, expected) && !file_contains(output, "(koniec vstupu)"), desc);
}

static void all_endings(void)
{
    check_ending(337, "koniec_uspech", "Vysledok: USPECH");
    check_ending(474, "koniec_prerusenie", "Vysledok: PRERUSENIE");
    check_ending(232, "koniec_vycerpanie", "Dovod: Tim je uplne vycerpany.");
    check_ending(168, "koniec_palivo", "Dovod: Doslo palivo a tim");
    check_ending(159, "koniec_palivo_zona", "Dovod: Doslo palivo uprostred nebezpecnej zony");
    check_ending(176, "koniec_uviaznutie", "Dovod: Tim uviazol");
}

int main(void)
{
    scenario_01();
    scenario_02();
    scenario_03();
    scenario_04();
    scenario_05();
    scenario_06();
    scenario_07();
    scenario_08();
    scenario_09();
    scenario_10();
    scenario_11();
    scenario_12();
    scenario_13();
    all_endings();
    return TEST_SUMMARY();
}

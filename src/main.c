/*
 * Subor:     main.c
 * Ucel:      vstupny bod, vyber seedu, herna slucka a prepojenie modulov
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "display.h"
#include "menu.h"
#include "movement.h"
#include "supplies.h"
#include "repair.h"
#include "survivors.h"
#include "endgame.h"
#include "summary.h"
#include "events.h"
#include "event_landslide.h"

/* Vymaze terminal. Na Windows prikaz cls, inde ANSI sekvencia
 * (kurzor hore, zmazat obrazovku aj historiu), ako prikaz clear. */
static void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
#endif
}

/* Seed z argumentu programu (./rescue 42), inak sa opyta hraca.
 * 0 znamena nahodny seed podla casu. */
static unsigned int choose_seed(int argc, char *argv[])
{
    int seed = 0;

    if (argc > 1 && parse_choice(argv[1], 0, SEED_MAX, &seed)) {
        /* seed je z argumentu */
    } else {
        if (argc > 1) {
            printf("Neplatny seed v argumente: %s\n", argv[1]);
        }
        printf("Zadaj seed (1-%d) alebo 0 pre nahodny:\n", SEED_MAX);
        seed = get_user_choice(0, SEED_MAX);
    }
    if (seed == 0) {
        return (unsigned int)time(NULL);
    }
    return (unsigned int)seed;
}

static void print_intro(const GameState *gs)
{
    printf("\n=== ZACHRANNA VYPRAVA PO KATASTROFE ===\n");
    printf("Po silnom zemetraseni vediete zachranny tim do postihnutej oblasti.\n");
    printf("Najdite prezivsich, hospodarte so zasobami a vratte sa na zakladnu.\n");
    printf("Seed: %u | Oblast ma %d miest, prezivsich je %d.\n",
           gs->seed, gs->location_count, gs->stats.total_survivors);
}

/* Zablokovana cesta: hrac sa moze pokusit prekazku odstranit. */
static void handle_blocked_road(GameState *gs, Direction dir)
{
    if (menu_blocked() != BLOCKED_CLEAR) {
        return;
    }
    if (clear_obstacle(gs)) {
        map_set_blocked(gs, gs->current, dir, 0);
        printf("Prekazku ste odstranili, cesta na %s je volna.\n", direction_name(dir));
    } else {
        printf("Prekazku sa nepodarilo odstranit.\n");
    }
}

/* Co sa stane po prichode: nebezpecenstvo, nahodna udalost, prezivsi. */
static void handle_arrival(GameState *gs)
{
    int lost = apply_arrival_hazard(gs);

    if (lost > 0) {
        printf("Na mieste hori! Tim stratil %d %% sil.\n", lost);
    }
    if (gs->current != BASE_INDEX) {
        run_random_event(gs);
    }
    if (gs->result == RESULT_RUNNING) {
        gs->result = check_game_over(gs);
    }
    if (gs->result == RESULT_RUNNING && gs->locations[gs->current].survivors > 0) {
        handle_survivors(gs);
    }
}

static void handle_move(GameState *gs, Direction dir)
{
    switch (game_move(gs, dir)) {
    case MOVE_NO_ROAD:
        printf("Tym smerom cesta nevedie. Vyberte iny smer.\n");
        return;
    case MOVE_BLOCKED:
        handle_blocked_road(gs, dir);
        return;
    case MOVE_TOO_WEAK:
        printf("Vozidlo je nepojazdne a tim nevladze ist pesky.\n");
        return;
    case MOVE_DROVE:
        printf("Presunuli ste sa vozidlom: %s.\n", gs->locations[gs->current].name);
        break;
    case MOVE_WALKED:
        printf("Vozidlo je nepojazdne (porucha alebo malo paliva).\n");
        printf("Tim isiel pesky: %s (-%d %% sil, %d kroky).\n",
               gs->locations[gs->current].name, WALK_STRENGTH_COST, WALK_STEPS);
        break;
    }
    handle_arrival(gs);
}

static void play_turn(GameState *gs)
{
    int choice;

    print_status(gs);
    print_location(gs);
    print_supply_warnings(gs);
    choice = menu_main();
    clear_screen();          /* nova obrazovka: vysledok akcie, potom novy stav */
    if (choice >= MENU_NORTH && choice <= MENU_WEST) {
        handle_move(gs, (Direction)(choice - MENU_NORTH));
    } else if (choice == MENU_REPAIR) {
        print_repair_result(gs, repair_vehicle(gs));
    } else {
        /* MENU_ABORT; aj neplatna volba (iba v kostre so stubmi) vypravu prerusi */
        gs->result = RESULT_ABORTED;
    }
}

static void run_game(GameState *gs)
{
    while (gs->result == RESULT_RUNNING) {
        play_turn(gs);
        if (gs->result == RESULT_RUNNING) {
            gs->result = check_game_over(gs);
        }
    }
}

int main(int argc, char *argv[])
{
    GameState game;
    unsigned int seed = choose_seed(argc, argv);

    init_random(seed);
    init_game(&game, seed);
    clear_screen();
    print_intro(&game);
    run_game(&game);
    print_summary(&game);
    return 0;
}

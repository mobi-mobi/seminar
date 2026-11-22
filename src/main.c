/*
 * Subor:     main.c
 * Ucel:      vstupny bod, seed, zaciatok hry a herna slucka
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "team.h"
#include "display.h"
#include "survivors.h"
#include "events.h"

/* Vymaze terminal: na Windows prikaz cls, inde ANSI sekvencia ako prikaz clear. */
static void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
#endif
}

/* Seed z argumentu (./rescue 42), inak sa opyta. 0 = nahodny podla casu. */
static unsigned int choose_seed(int argc, char *argv[])
{
    long seed = 0;

    if (argc > 1) {
        seed = strtol(argv[1], NULL, 10);
    } else {
        printf("Zadaj seed (1-1000000) alebo 0 pre nahodny:\n");
        seed = get_user_choice(0, 1000000);
    }
    if (seed <= 0) {
        return (unsigned int)time(NULL);
    }
    return (unsigned int)seed;
}

static void init_game(GameState *gs, unsigned int seed)
{
    memset(gs, 0, sizeof *gs);
    gs->seed = seed;
    gs->team.water = START_WATER;
    gs->team.food = START_FOOD;
    gs->team.medkit = START_MEDKIT;
    gs->team.repair_kit = START_REPAIR_KIT;
    gs->team.strength = 100;
    gs->vehicle.fuel = START_FUEL;
    gs->vehicle.condition = 100;
    gs->result = RUNNING;
    init_map(gs);                        /* tim zacina na zakladni (current = 0) */
}

/* Jeden tah: stav, menu, akcia. Obrazovka sa vymaze hned po volbe, takze
 * na novej obrazovke je vysledok akcie a pod nim novy stav. */
static void play_turn(GameState *gs)
{
    int choice;

    print_status(gs);
    print_location(gs);
    print_warnings(gs);
    choice = menu_main();
    clear_screen();
    if (choice >= 1 && choice <= 4) {
        if (move_team(gs, (Direction)(choice - 1))) {
            if (gs->current != BASE) {
                run_random_event(gs);    /* moze tim vratit spat */
            }
            if (gs->result == RUNNING) {
                handle_survivors(gs);
            }
        }
    } else if (choice == 5) {
        repair_vehicle(gs);
    } else {
        gs->result = ABORTED;            /* 6, aj neplatna volba zo stubov v kostre */
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    GameState game;
    unsigned int seed = choose_seed(argc, argv);

    init_random(seed);
    init_game(&game, seed);
    clear_screen();
    printf("=== ZACHRANNA VYPRAVA PO KATASTROFE ===\n");
    printf("Najdite prezivsich, hospodarte so zasobami a vratte sa na zakladnu.\n");
    printf("Seed: %u | Miest: %d | Prezivsich: %d\n\n", seed, game.location_count, game.total_survivors);
    while (game.result == RUNNING) {
        play_turn(&game);
        game.result = check_game_over(&game);
    }
    print_summary(&game);
    return 0;
}

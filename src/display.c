/*
 * Subor:     display.c
 * Ucel:      vypisy: stav timu, lokacia, menu, zaverecne hodnotenie
 * Vlastnik:  Krystof (stav, lokacia), Ondrej (menu, hodnotenie)
 * Tyzden:    3, 5
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "display.h"

/* @TASK krystof 3 print_status: vypis zasob, vozidla a sil timu */
void print_status(const GameState *gs)
{
    /* @BEGIN */
    printf("--- Stav vypravy (krok %d) ---\n", gs->steps);
    printf("Palivo: %d | Voda: %d | Jedlo: %d | Zdrav. material: %d | Opravarensky material: %d\n",
           gs->vehicle.fuel, gs->team.water, gs->team.food, gs->team.medkit, gs->team.repair_kit);
    printf("Vozidlo: %d %%%s | Sily timu: %d %% | Zachraneni: %d\n",
           gs->vehicle.condition, gs->vehicle.broken ? " (PORUCHA MOTORA)" : "",
           gs->team.strength, gs->rescued);
    /* @END */
}

/* @TASK krystof 3 print_location: vypis aktualnej lokacie a smerov */
void print_location(const GameState *gs)
{
    /* @BEGIN */
    const char *terrains[] = { "zakladna", "cesta", "dedina", "les", "rieka", "hory" };
    const char *states[] = { "bezpecna", "poskodena", "nebezpecna" };
    const char *hazards[] = { "ziadne", "poskodena cesta", "poziar", "zosuv pody" };
    const char *directions[] = { "sever", "juh", "vychod", "zapad" };
    const Location *loc = &gs->locations[gs->current];
    int d;

    if (gs->current == BASE) {
        printf("Nachadzate sa na zakladni.\n");
    } else {
        printf("Nachadzate sa: %s (%s), stav: %s, nebezpecenstvo: %s\n", loc->name,
               terrains[loc->terrain], states[loc->state], hazards[loc->hazard]);
    }
    if (loc->survivors > 0) {
        printf("Prezivsi na mieste: %d (z toho zraneni: %d)\n", loc->survivors, loc->injured);
    }
    printf("Dostupne smery:\n");
    for (d = 0; d < 4; d++) {
        if (loc->neighbors[d] != NO_ROAD) {
            printf("  %d %-6s -> %s%s\n", d + 1, directions[d],
                   gs->locations[loc->neighbors[d]].name,
                   loc->blocked[d] ? " (ZABLOKOVANE)" : "");
        }
    }
    /* @END */
}

/* @TASK ondrej 3 menu_main: vypis hlavneho menu a nacitanie volby */
int menu_main(void)
{
    /* @BEGIN */
    printf("\nCo urobite?\n");
    printf("  1 - ist na sever\n");
    printf("  2 - ist na juh\n");
    printf("  3 - ist na vychod\n");
    printf("  4 - ist na zapad\n");
    printf("  5 - opravit vozidlo\n");
    printf("  6 - prerusit vypravu\n");
    return get_user_choice(1, 6);
    /* @END */
}

/* @TASK ondrej 5 print_summary: zaverecne hodnotenie vypravy */
void print_summary(const GameState *gs)
{
    /* @BEGIN */
    const char *reasons[] = {           /* v poradi ako GameResult v rescue.h */
        "Hra este bezi.",
        "Tim sa vratil na zakladnu so zachranenymi ludmi.",
        "Vyprava bola prerusena.",
        "Tim je uplne vycerpany.",
        "Tim nemoze pokracovat: vozidlo nejde (porucha alebo palivo) a tim nevladze ist pesky.",
        "Vyprava trvala prilis dlho (casovy limit)."
    };
    int percent = gs->total_survivors > 0 ? gs->rescued * 100 / gs->total_survivors : 0;

    printf("\n========== ZAVERECNE HODNOTENIE ==========\n");
    printf("Vysledok: %s\n", gs->result == SUCCESS ? "USPECH"
                             : gs->result == ABORTED ? "PRERUSENIE" : "NEUSPECH");
    printf("Dovod: %s\n", reasons[gs->result]);
    printf("Zachraneni: %d z %d (%d %%)\n", gs->rescued, gs->total_survivors, percent);
    if (gs->rescued > 0 && gs->result != SUCCESS) {
        printf("Tim zachranil ludi (%d), ale nedostal sa s nimi na zakladnu.\n", gs->rescued);
    }
    printf("Palivo:                spotrebovane %3d, zostava %3d\n", START_FUEL - gs->vehicle.fuel, gs->vehicle.fuel);
    printf("Voda:                  spotrebovana %3d, zostava %3d\n", START_WATER - gs->team.water, gs->team.water);
    printf("Jedlo:                 spotrebovane %3d, zostava %3d\n", START_FOOD - gs->team.food, gs->team.food);
    printf("Zdravotnicky material: spotrebovany %3d, zostava %3d\n", START_MEDKIT - gs->team.medkit, gs->team.medkit);
    printf("Opravarensky material: spotrebovany %3d, zostava %3d\n", START_REPAIR_KIT - gs->team.repair_kit, gs->team.repair_kit);
    printf("Stav vozidla: %d %% | Sily timu: %d %%\n", gs->vehicle.condition, gs->team.strength);
    printf("Pocet krokov: %d | Nahodne udalosti: %d | Zvladnute krizy: %d\n",
           gs->steps, gs->events, gs->crises);
    printf("Seed: %u\n", gs->seed);
    /* @END */
}

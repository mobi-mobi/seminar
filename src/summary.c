/*
 * Subor:     summary.c
 * Ucel:      zaverecne hodnotenie vypravy
 * Vlastnik:  Ondrej
 * Tyzden:    5
 */
#include <stdio.h>
#include "rescue.h"
#include "summary.h"

/* @TASK ondrej result_title: kratky nazov vysledku */
const char *result_title(GameResult result)
{
    /* @BEGIN */
    switch (result) {
    case RESULT_SUCCESS: return "USPECH";
    case RESULT_ABORTED: return "PRERUSENIE";
    case RESULT_RUNNING: return "HRA BEZI";
    default:             return "NEUSPECH";
    }
    /* @END */
}

/* @TASK ondrej result_reason: dovod konca vypravy */
const char *result_reason(const GameState *gs)
{
    /* @BEGIN */
    switch (gs->result) {
    case RESULT_SUCCESS:
        return "Tim sa vratil na zakladnu so zachranenymi ludmi.";
    case RESULT_ABORTED:
        return "Vyprava bola prerusena.";
    case RESULT_VEHICLE_DESTROYED:
        return "Vozidlo bolo znicene.";
    case RESULT_EXHAUSTED:
        return "Tim je uplne vycerpany.";
    case RESULT_NO_FUEL:
        if (gs->locations[gs->current].state == STATE_DANGEROUS) {
            return "Doslo palivo uprostred nebezpecnej zony a tim nevladze ist pesky.";
        }
        return "Doslo palivo a tim nevladze ist pesky.";
    case RESULT_STUCK:
        return "Tim uviazol: nemoze pokracovat vozidlom, pesky ani odstranit prekazku.";
    case RESULT_TIME_LIMIT:
        return "Vyprava trvala prilis dlho (casovy limit).";
    case RESULT_RUNNING:
        break;
    }
    return "Hra este bezi.";
    /* @END */
}

/* @TASK ondrej rescued_percent: percento zachranenych */
int rescued_percent(const Stats *stats)
{
    /* @BEGIN */
    if (stats->total_survivors == 0) {
        return 0;
    }
    return stats->rescued * 100 / stats->total_survivors;
    /* @END */
}

/* @TASK ondrej print_resources: spotrebovane a zostavajuce zdroje */
void print_resources(const GameState *gs)
{
    /* @BEGIN */
    printf("Palivo:                 spotrebovane %3d, zostava %3d\n",
           START_FUEL - gs->vehicle.fuel, gs->vehicle.fuel);
    printf("Voda:                   spotrebovana %3d, zostava %3d\n",
           START_WATER - gs->team.water, gs->team.water);
    printf("Jedlo:                  spotrebovane %3d, zostava %3d\n",
           START_FOOD - gs->team.food, gs->team.food);
    printf("Zdravotnicky material:  spotrebovany %3d, zostava %3d\n",
           START_MEDKIT - gs->team.medkit, gs->team.medkit);
    printf("Opravarensky material:  spotrebovany %3d, zostava %3d\n",
           START_REPAIR_KIT - gs->team.repair_kit, gs->team.repair_kit);
    /* @END */
}

/* @TASK ondrej print_summary: cele zaverecne hodnotenie */
void print_summary(const GameState *gs)
{
    /* @BEGIN */
    printf("\n========== ZAVERECNE HODNOTENIE ==========\n");
    printf("Vysledok: %s\n", result_title(gs->result));
    printf("Dovod: %s\n", result_reason(gs));
    printf("Zachraneni: %d z %d (%d %%)\n", gs->stats.rescued,
           gs->stats.total_survivors, rescued_percent(&gs->stats));
    if (gs->stats.rescued > 0 && gs->result != RESULT_SUCCESS) {
        printf("Tim zachranil ludi (%d), ale nedostal sa s nimi na zakladnu.\n",
               gs->stats.rescued);
    }
    print_resources(gs);
    printf("Stav vozidla: %d %%\n", gs->vehicle.condition);
    printf("Sily timu: %d %%\n", gs->team.strength);
    printf("Pocet krokov: %d\n", gs->stats.steps);
    printf("Nahodne udalosti: %d\n", gs->stats.events);
    printf("Zvladnute krizove situacie: %d\n", gs->stats.crises);
    printf("Seed: %u\n", gs->seed);
    printf("Zachranna operacia skoncila.\n");
    /* @END */
}

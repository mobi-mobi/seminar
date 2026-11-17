/*
 * Subor:     survivors.c
 * Ucel:      zachrana prezivsich
 * Vlastnik:  Krystof
 * Tyzden:    5
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "supplies.h"
#include "survivors.h"

/* @TASK krystof treatable_injured: kolko zranenych staci material osetrit */
int treatable_injured(int injured, int medkit)
{
    /* @BEGIN */
    int possible = medkit / MEDKIT_PER_INJURED;

    if (possible < injured) {
        return possible;
    }
    return injured;
    /* @END */
}

/* @TASK krystof rescue_survivors: zachrana ludi na aktualnej lokacii */
int rescue_survivors(GameState *gs)
{
    /* @BEGIN */
    Location *loc = &gs->locations[gs->current];
    int healthy = loc->survivors - loc->injured;
    int treated = treatable_injured(loc->injured, gs->team.medkit);
    int rescued = healthy + treated;

    gs->team.medkit -= treated * MEDKIT_PER_INJURED;
    loc->survivors -= rescued;
    loc->injured -= treated;
    gs->stats.rescued += rescued;
    if (rescued > 0) {
        game_advance_turn(gs, 1);
    }
    return rescued;
    /* @END */
}

/* @TASK krystof ask_help_survivors: otazka pri najdeni prezivsich */
int ask_help_survivors(const GameState *gs)
{
    /* @BEGIN */
    const Location *loc = &gs->locations[gs->current];

    printf("\nNasli ste skupinu prezivsich (pocet ludi: %d).\n", loc->survivors);
    if (loc->injured > 0) {
        printf("Zranenych je %d, kazdy potrebuje %d zdravotnickeho materialu (mate %d).\n",
               loc->injured, MEDKIT_PER_INJURED, gs->team.medkit);
    }
    printf("Co urobite?\n");
    printf("  1 - poskytnut pomoc\n");
    printf("  2 - pokracovat dalej\n");
    return get_user_choice(SURVIVORS_HELP, SURVIVORS_CONTINUE);
    /* @END */
}

/* @TASK krystof handle_survivors: dialog pri prezivsich a vypis vysledku */
void handle_survivors(GameState *gs)
{
    /* @BEGIN */
    int rescued;
    const Location *loc = &gs->locations[gs->current];

    if (ask_help_survivors(gs) != SURVIVORS_HELP) {
        printf("Pokracujete dalej, ludia zostavaju na mieste.\n");
        return;
    }
    rescued = rescue_survivors(gs);
    printf("Zachranenych ludi: %d (spolu %d).\n", rescued, gs->stats.rescued);
    if (loc->survivors > 0) {
        printf("Na %d zranenych nestacil zdravotnicky material, zostavaju na mieste.\n",
               loc->survivors);
    }
    /* @END */
}

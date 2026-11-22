/*
 * Subor:     survivors.c
 * Ucel:      zachrana prezivsich
 * Vlastnik:  Krystof
 * Tyzden:    5
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "team.h"
#include "survivors.h"

/* @TASK krystof 5 handle_survivors: otazka hracovi a zachrana prezivsich */
void handle_survivors(GameState *gs)
{
    /* @BEGIN */
    Location *loc = &gs->locations[gs->current];
    int healthy, treated;

    if (loc->survivors == 0) {
        return;
    }
    printf("\nNasli ste skupinu prezivsich (pocet ludi: %d, z toho zraneni: %d).\n",
           loc->survivors, loc->injured);
    printf("Kazdy zraneny potrebuje %d zdravotnickeho materialu, mate %d.\n",
           MEDKIT_PER_INJURED, gs->team.medkit);
    printf("  1 - poskytnut pomoc\n  2 - pokracovat dalej\n");
    if (get_user_choice(1, 2) == 2) {
        printf("Pokracujete dalej, ludia zostavaju na mieste.\n");
        return;
    }
    healthy = loc->survivors - loc->injured;
    treated = gs->team.medkit / MEDKIT_PER_INJURED;   /* na kolko zranenych staci material */
    if (treated > loc->injured) {
        treated = loc->injured;
    }
    gs->team.medkit -= treated * MEDKIT_PER_INJURED;
    gs->rescued += healthy + treated;
    loc->survivors -= healthy + treated;
    loc->injured -= treated;
    if (healthy + treated > 0) {
        advance_turn(gs, 1);
    }
    printf("Zachranenych ludi: %d.\n", healthy + treated);
    if (loc->survivors > 0) {
        printf("Pre %d zranenych nestacil material, zostavaju na mieste.\n", loc->survivors);
    }
    /* @END */
}

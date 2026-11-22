/*
 * Subor:     survivors.h
 * Ucel:      zachrana prezivsich
 * Vlastnik:  Krystof
 * Tyzden:    5
 */
#ifndef SURVIVORS_H
#define SURVIVORS_H

#include "rescue.h"

/* Ak su na mieste prezivsi, opyta sa hraca (pomoct / pokracovat) a zachrani,
 * kolko sa da. Zdravi idu vzdy, kazdy zraneny stoji 2 zdravotnickeho materialu. */
void handle_survivors(GameState *gs);

#endif

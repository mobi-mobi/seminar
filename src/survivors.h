/*
 * Subor:     survivors.h
 * Ucel:      zachrana prezivsich
 * Vlastnik:  Krystof
 * Tyzden:    5
 */
#ifndef SURVIVORS_H
#define SURVIVORS_H

#include "rescue.h"

#define SURVIVORS_HELP     1
#define SURVIVORS_CONTINUE 2

/* Kolko zranenych sa da osetrit, ked kazdy stoji 2 zdravotnickeho materialu. */
int treatable_injured(int injured, int medkit);

/* Zachrani ludi na aktualnej lokacii. Zdravi idu vzdy, zraneni podla
 * materialu. Ak sa niekto zachranil, trva to jeden krok. Vrati pocet. */
int rescue_survivors(GameState *gs);

/* Opyta sa hraca: 1 = poskytnut pomoc, 2 = pokracovat dalej. */
int ask_help_survivors(const GameState *gs);

/* Cely dialog pri prezivsich: otazka, zachrana a vypis vysledku. */
void handle_survivors(GameState *gs);

#endif

/*
 * Subor:     summary.h
 * Ucel:      zaverecne hodnotenie vypravy
 * Vlastnik:  Ondrej
 * Tyzden:    5
 */
#ifndef SUMMARY_H
#define SUMMARY_H

#include "rescue.h"

/* Kratky nazov vysledku: USPECH, NEUSPECH alebo PRERUSENIE. */
const char *result_title(GameResult result);

/* Dovod konca vypravy ako veta. */
const char *result_reason(const GameState *gs);

/* Percento zachranenych zo vsetkych prezivsich na mape. */
int rescued_percent(const Stats *stats);

/* Vypise spotrebovane a zostavajuce zdroje. */
void print_resources(const GameState *gs);

/* Vypise cele zaverecne hodnotenie. */
void print_summary(const GameState *gs);

#endif

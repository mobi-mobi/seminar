/*
 * Subor:     display.h
 * Ucel:      vypisy: stav timu, lokacia, menu, zaverecne hodnotenie
 * Vlastnik:  Krystof (stav, lokacia), Ondrej (menu, hodnotenie)
 * Tyzden:    3, 5
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include "rescue.h"

/* Krystof: zasoby, vozidlo, sily, kroky, zachraneni. */
void print_status(const GameState *gs);

/* Krystof: aktualna lokacia, prezivsi a dostupne smery. */
void print_location(const GameState *gs);

/* Ondrej: vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);

/* Ondrej: zaverecne hodnotenie vypravy. */
void print_summary(const GameState *gs);

#endif

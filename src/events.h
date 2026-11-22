/*
 * Subor:     events.h
 * Ucel:      nahodne udalosti: zosuv pody, zemetrasenie, porucha motora
 * Vlastnik:  Michal (vyber, zemetrasenie), Ondrej (zosuv), Krystof (porucha)
 * Tyzden:    6
 */
#ifndef EVENTS_H
#define EVENTS_H

#include "rescue.h"

/* Michal: po presune mimo zakladne mozno spusti udalost (30 %, potom 2 presuny pauza). */
void run_random_event(GameState *gs);

/* Michal: vozidlo -8 az -20 %, zablokuje sa cesta (iba ak mapa zostane suvisla),
 * s 60 % sa zhorsi jedno miesto (vzdy, ak sa ziadna cesta zablokovat nedala). */
void earthquake(GameState *gs);

/* Ondrej: hrac voli obist / odstranit / vratit sa. */
void landslide(GameState *gs);

/* Krystof: motor prestane fungovat, hrac voli opravit / pesky / prerusit. */
void engine_failure(GameState *gs);

#endif

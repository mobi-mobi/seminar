/*
 * Subor:     event_engine.h
 * Ucel:      porucha motora
 * Vlastnik:  Krystof
 * Tyzden:    6
 */
#ifndef EVENT_ENGINE_H
#define EVENT_ENGINE_H

#include "rescue.h"

/* Motor prestane fungovat: stav -5 az -15 % (najmenej zostane 1 %).
 * Vrati velkost poskodenia. */
int engine_failure_start(GameState *gs);

/* Vypise moznosti a vrati volbu: 1 opravit, 2 pokracovat pesky, 3 prerusit. */
int ask_engine_choice(const GameState *gs);

/* Cela porucha motora aj s vypisom. */
void handle_engine_failure(GameState *gs);

#endif

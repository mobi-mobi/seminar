/*
 * Subor:     events.h
 * Ucel:      vyber nahodnej udalosti, odpocet po udalosti, zemetrasenie
 * Vlastnik:  Michal
 * Tyzden:    6
 */
#ifndef EVENTS_H
#define EVENTS_H

#include "rescue.h"

/* Rozhodne, ci po presune nastane udalost. Po udalosti nasleduju
 * dva presuny bez udalosti (odpocet event_cooldown). */
int event_should_happen(GameState *gs);

/* Vyberie udalost podla vah. Porucha motora iba ked vozidlo funguje. */
EventType pick_event(const GameState *gs);

/* Zemetrasenie: poskodi vozidlo, vrati velkost poskodenia. */
int quake_damage_vehicle(GameState *gs);

/* Zemetrasenie: zablokuje nahodnu volnu cestu. Vrati 1, ak nejaku zablokovalo,
 * a do *loc a *dir zapise, ktoru. */
int quake_block_road(GameState *gs, int *loc, int *dir);

/* Zemetrasenie: s pravdepodobnostou 60 % zhorsi stav jednej lokacie.
 * Vrati jej index alebo NO_LOCATION. */
int quake_worsen_location(GameState *gs);

/* Cele zemetrasenie aj s vypisom. */
void handle_earthquake(GameState *gs);

/* Po presune mimo zakladne: mozno spusti nahodnu udalost. */
void run_random_event(GameState *gs);

#endif

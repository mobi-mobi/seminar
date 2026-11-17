/*
 * Subor:     movement.h
 * Ucel:      zaciatok hry a pravidla presunu medzi lokaciami (bez vypisov)
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "rescue.h"

/* Pripravi novu vypravu: zasoby, vozidlo, mapa, tim na zakladni. */
void init_game(GameState *gs, unsigned int seed);

/* Vrati 1, ak tim vladze ist pesky (sily vacsie ako cena chodze). */
int can_walk(const Team *team);

/* Pokusi sa presunut tim v smere dir. Ak presun nejde, stav sa nezmeni. */
MoveResult game_move(GameState *gs, Direction dir);

/* Efekt nebezpecenstva pri prichode (poziar uberie sily). Vrati stratu sil. */
int apply_arrival_hazard(GameState *gs);

/* Vrati tim na lokaciu, z ktorej prisiel. */
void return_to_previous(GameState *gs);

#endif

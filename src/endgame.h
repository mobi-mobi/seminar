/*
 * Subor:     endgame.h
 * Ucel:      vyhodnotenie konca hry
 * Vlastnik:  Michal
 * Tyzden:    5
 */
#ifndef ENDGAME_H
#define ENDGAME_H

#include "rescue.h"

/* Da sa z aktualnej lokacie odist smerom dir (vozidlom, pesky alebo
 * odstranenim prekazky)? */
int can_leave_by(const GameState *gs, Direction dir);

/* Vrati 1, ak tim este moze nejako pokracovat. */
int team_can_continue(const GameState *gs);

/* Vrati 1, ak vozidlo funguje, ale palivo nestaci na ziadnu volnu cestu. */
int fuel_is_short(const GameState *gs);

/* Vyhodnoti stav hry. Uspech ma prednost pred vsetkymi neuspechmi. */
GameResult check_game_over(const GameState *gs);

#endif

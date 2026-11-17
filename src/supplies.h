/*
 * Subor:     supplies.h
 * Ucel:      voda, jedlo, sily timu, kroky a upozornenia
 * Vlastnik:  Krystof
 * Tyzden:    4
 */
#ifndef SUPPLIES_H
#define SUPPLIES_H

#include "rescue.h"

/* Odohra jeden krok: voda -1, kazdy druhy krok jedlo -1,
 * bez vody alebo jedla tim straca 20 % sil. */
void advance_one_step(GameState *gs);

/* Odohra count krokov (niektore akcie trvaju 2 kroky). */
void game_advance_turn(GameState *gs, int count);

/* Znizi sily timu o amount %, najmenej na 0. */
void lose_strength(Team *team, int amount);

/* Vrati 1, ak je zasoba nizka (5 a menej). */
int supply_is_low(int amount);

/* Vypise upozornenia na nizke zasoby. */
void print_supply_warnings(const GameState *gs);

#endif

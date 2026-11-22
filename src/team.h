/*
 * Subor:     team.h
 * Ucel:      vozidlo, zasoby, sily timu, oprava a koniec hry
 * Vlastnik:  Ondrej (palivo), Krystof (zasoby), Matej (oprava), Michal (koniec hry)
 * Tyzden:    4 - 5
 */
#ifndef TEAM_H
#define TEAM_H

#include "rescue.h"

/* Ondrej: palivo na presun do lokacie (teren, stav, zosuv). */
int fuel_cost(const Location *loc);

/* Ondrej: opotrebenie vozidla v % pri presune do lokacie (+ nahodnych 0-1 %). */
int wear_cost(const Location *loc);

/* Ondrej: 1, ak motor ide, stav je nad 0 a paliva je aspon fuel_needed. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);

/* Krystof: odohra count krokov (voda, jedlo, strata sil pri nedostatku). */
void advance_turn(GameState *gs, int count);

/* Krystof: upozornenia na nizke zasoby. */
void print_warnings(const GameState *gs);

/* Matej: oprava vozidla za opravarensky material. Vypise vysledok.
 * Vrati 1, ak sa oprava podarila, inak 0. */
int repair_vehicle(GameState *gs);

/* Michal: vyhodnoti, ci hra skoncila a preco. */
GameResult check_game_over(const GameState *gs);

#endif

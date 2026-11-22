/*
 * Subor:     map.h
 * Ucel:      generovanie mapy a presun timu po nej
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#ifndef MAP_H
#define MAP_H

#include "rescue.h"

/* Vygeneruje novu suvislu mapu 6 az 10 lokacii, zakladna je v strede. */
void init_map(GameState *gs);

/* Opacny smer: sever <-> juh, vychod <-> zapad. */
Direction opposite_direction(Direction dir);

/* Policko vedla (x, y) v smere dir. Vrati 0, ak je mimo mriezky. */
int neighbor_cell(int x, int y, Direction dir, int *nx, int *ny);

/* Zablokuje (blocked = 1) alebo uvolni (0) cestu z lokacie loc v smere dir, v oboch smeroch. */
void set_blocked(GameState *gs, int loc, Direction dir, int blocked);

/* Vrati 1, ak sa zo zakladne da po volnych cestach dostat na kazdu lokaciu. */
int map_is_connected(const GameState *gs);

/* Presunie tim v smere dir (vozidlom, alebo pesky). Vypise, co sa stalo.
 * Vrati 1, ak sa tim presunul, inak 0 a nic sa nezmeni. */
int move_team(GameState *gs, Direction dir);

#endif

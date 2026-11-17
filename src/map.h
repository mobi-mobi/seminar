/*
 * Subor:     map.h
 * Ucel:      generovanie mapy, cesty medzi lokaciami, suvislost
 * Vlastnik:  Michal
 * Tyzden:    3
 */
#ifndef MAP_H
#define MAP_H

#include "rescue.h"

/* Vygeneruje novu suvislu mapu 6 az 10 lokacii so zakladnou v strede. */
void init_map(GameState *gs);

/* Opacny smer (sever <-> juh, vychod <-> zapad). */
Direction opposite_direction(Direction dir);

/* Policko vedla (x, y) v smere dir. Vrati 0, ak je mimo mriezky. */
int neighbor_cell(int x, int y, Direction dir, int *nx, int *ny);

/* Obojsmerne prepoji lokaciu a so susednou lokaciou v smere dir. */
void map_connect(GameState *gs, int a, Direction dir);

/* Zablokuje alebo odblokuje cestu z lokacie loc v smere dir (v oboch smeroch). */
void map_set_blocked(GameState *gs, int loc, Direction dir, int blocked);

/* Vrati 1, ak sa zo zakladne da dostat na kazdu lokaciu (blokovanie sa ignoruje). */
int map_is_connected(const GameState *gs);

/* Nahodny stav lokacie: bezpecna 40 %, poskodena 35 %, nebezpecna 25 %. */
LocationState random_state(void);

/* Nahodne nebezpecenstvo pre dany stav (bezpecna lokacia ziadne nema). */
Hazard random_hazard(LocationState state);

/* Pocet lokacii, na ktorych su prezivsi. */
int count_survivor_locations(const GameState *gs);

#endif

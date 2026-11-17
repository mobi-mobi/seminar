/*
 * Subor:     event_landslide.h
 * Ucel:      zosuv pody a odstranovanie prekazok
 * Vlastnik:  Ondrej
 * Tyzden:    6
 */
#ifndef EVENT_LANDSLIDE_H
#define EVENT_LANDSLIDE_H

#include "rescue.h"

/* Da sa zosuv obist? (vozidlo pojazdne a ma 6 paliva) */
int can_detour(const GameState *gs);

/* Obist: 6 paliva, -4 % vozidla, 1 krok, uspech 70 %.
 * Pri neuspechu dalsich -8 % a navrat na predchadzajucu lokaciu. Vrati 1 pri uspechu. */
int landslide_detour(GameState *gs);

/* Odstranit prekazku: 2 kroky, -10 % sil, uspech 60 %. Vrati 1 pri uspechu.
 * Pouziva sa pri zosuve aj pri zablokovanej ceste. */
int clear_obstacle(GameState *gs);

/* Vratit sa: 4 paliva (1 krok), ak vozidlo nejde, tak pesky. */
void landslide_retreat(GameState *gs);

/* Vypise moznosti a vrati volbu 1-3 (obist sa da vybrat iba ak je mozne). */
int ask_landslide_choice(const GameState *gs);

/* Cely zosuv pody aj s vypisom. */
void handle_landslide(GameState *gs);

#endif

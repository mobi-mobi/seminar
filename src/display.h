/*
 * Subor:     display.h
 * Ucel:      vypis stavu timu, lokacie a prevody enumov na text
 * Vlastnik:  Krystof
 * Tyzden:    3
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include "rescue.h"

const char *terrain_name(Terrain terrain);
const char *state_name(LocationState state);
const char *hazard_name(Hazard hazard);
const char *direction_name(Direction dir);

/* Vypise zasoby, stav vozidla, sily timu a pocet krokov. */
void print_status(const GameState *gs);

/* Vypise aktualnu lokaciu: nazov, teren, stav, nebezpecenstvo, prezivsich. */
void print_location(const GameState *gs);

/* Vypise smery z aktualnej lokacie, zablokovane s oznacenim. */
void print_directions(const GameState *gs);

#endif

/*
 * Subor:     vehicle.h
 * Ucel:      spotreba paliva a opotrebenie vozidla
 * Vlastnik:  Ondrej
 * Tyzden:    4
 */
#ifndef VEHICLE_H
#define VEHICLE_H

#include "rescue.h"

/* Palivo na presun do lokacie loc: podla terenu, stavu a nebezpecenstva. */
int fuel_cost(const Location *loc);

/* Opotrebenie vozidla (v %) pri presune do loc. Obsahuje nahodnych 0-1 %. */
int wear_cost(const Location *loc);

/* Poskodi vozidlo o amount %. Stav neklesne pod 0. */
void damage_vehicle(Vehicle *vehicle, int amount);

/* Vrati 1, ak vozidlo funguje a ma aspon fuel_needed paliva. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);

#endif

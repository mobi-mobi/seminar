/*
 * Subor:     vehicle.c
 * Ucel:      spotreba paliva a opotrebenie vozidla
 * Vlastnik:  Ondrej
 * Tyzden:    4
 */
#include "rescue.h"
#include "utils.h"
#include "vehicle.h"

/* @TASK ondrej fuel_cost: vypocet spotreby paliva podla terenu a stavu */
int fuel_cost(const Location *loc)
{
    /* @BEGIN */
    int cost;

    switch (loc->terrain) {
    case TERRAIN_VILLAGE:  cost = FUEL_VILLAGE;  break;
    case TERRAIN_FOREST:   cost = FUEL_FOREST;   break;
    case TERRAIN_RIVER:    cost = FUEL_RIVER;    break;
    case TERRAIN_MOUNTAIN: cost = FUEL_MOUNTAIN; break;
    default:               cost = FUEL_ROAD;     break;   /* cesta a zakladna */
    }
    if (loc->state == STATE_DAMAGED) {
        cost += FUEL_DAMAGED_EXTRA;
    } else if (loc->state == STATE_DANGEROUS) {
        cost += FUEL_DANGEROUS_EXTRA;
    }
    if (loc->hazard == HAZARD_LANDSLIDE) {
        cost += HAZARD_LANDSLIDE_FUEL;
    }
    return cost;
    /* @END */
}

/* @TASK ondrej wear_cost: vypocet opotrebenia vozidla podla terenu a stavu */
int wear_cost(const Location *loc)
{
    /* @BEGIN */
    int wear;

    switch (loc->terrain) {
    case TERRAIN_VILLAGE:  wear = WEAR_VILLAGE;  break;
    case TERRAIN_FOREST:   wear = WEAR_FOREST;   break;
    case TERRAIN_RIVER:    wear = WEAR_RIVER;    break;
    case TERRAIN_MOUNTAIN: wear = WEAR_MOUNTAIN; break;
    default:               wear = WEAR_ROAD;     break;
    }
    if (loc->state == STATE_DAMAGED) {
        wear += WEAR_DAMAGED_EXTRA;
    } else if (loc->state == STATE_DANGEROUS) {
        wear += WEAR_DANGEROUS_EXTRA;
    }
    if (loc->hazard == HAZARD_DAMAGED_ROAD) {
        wear += HAZARD_ROAD_WEAR;
    }
    return wear + rand_range(0, WEAR_RANDOM_MAX);
    /* @END */
}

/* @TASK ondrej damage_vehicle: znizenie stavu vozidla, najmenej na 0 */
void damage_vehicle(Vehicle *vehicle, int amount)
{
    /* @BEGIN */
    vehicle->condition = clamp(vehicle->condition - amount, 0, MAX_PERCENT);
    /* @END */
}

/* @TASK ondrej vehicle_can_drive: moze vozidlo ist a ma dost paliva? */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed)
{
    /* @BEGIN */
    return !vehicle->broken && vehicle->condition > 0 && vehicle->fuel >= fuel_needed;
    /* @END */
}

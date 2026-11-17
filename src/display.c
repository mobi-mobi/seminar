/*
 * Subor:     display.c
 * Ucel:      vypis stavu timu, lokacie a prevody enumov na text
 * Vlastnik:  Krystof
 * Tyzden:    3
 */
#include <stdio.h>
#include "rescue.h"
#include "display.h"

/* @TASK krystof terrain_name: nazov terenu ako text */
const char *terrain_name(Terrain terrain)
{
    /* @BEGIN */
    switch (terrain) {
    case TERRAIN_BASE:     return "zakladna";
    case TERRAIN_ROAD:     return "cesta";
    case TERRAIN_VILLAGE:  return "dedina";
    case TERRAIN_FOREST:   return "les";
    case TERRAIN_RIVER:    return "rieka";
    case TERRAIN_MOUNTAIN: return "hory";
    }
    return "?";
    /* @END */
}

/* @TASK krystof state_name: stav lokacie ako text */
const char *state_name(LocationState state)
{
    /* @BEGIN */
    switch (state) {
    case STATE_SAFE:      return "bezpecna";
    case STATE_DAMAGED:   return "poskodena";
    case STATE_DANGEROUS: return "nebezpecna";
    }
    return "?";
    /* @END */
}

/* @TASK krystof hazard_name: nebezpecenstvo ako text */
const char *hazard_name(Hazard hazard)
{
    /* @BEGIN */
    switch (hazard) {
    case HAZARD_NONE:         return "ziadne";
    case HAZARD_DAMAGED_ROAD: return "poskodena cesta";
    case HAZARD_FIRE:         return "poziar";
    case HAZARD_LANDSLIDE:    return "zosuv pody";
    }
    return "?";
    /* @END */
}

/* @TASK krystof direction_name: smer ako text */
const char *direction_name(Direction dir)
{
    /* @BEGIN */
    switch (dir) {
    case DIR_NORTH: return "sever";
    case DIR_SOUTH: return "juh";
    case DIR_EAST:  return "vychod";
    case DIR_WEST:  return "zapad";
    }
    return "?";
    /* @END */
}

/* @TASK krystof print_status: vypis zasob, vozidla a sil timu */
void print_status(const GameState *gs)
{
    /* @BEGIN */
    printf("\n--- Stav vypravy (krok %d) ---\n", gs->stats.steps);
    printf("Palivo: %d | Voda: %d | Jedlo: %d | Zdrav. material: %d | Opravarensky material: %d\n",
           gs->vehicle.fuel, gs->team.water, gs->team.food,
           gs->team.medkit, gs->team.repair_kit);
    printf("Vozidlo: %d %%%s | Sily timu: %d %% | Zachraneni: %d\n",
           gs->vehicle.condition,
           gs->vehicle.broken ? " (PORUCHA MOTORA)" : "",
           gs->team.strength, gs->stats.rescued);
    /* @END */
}

/* @TASK krystof print_location: vypis aktualnej lokacie */
void print_location(const GameState *gs)
{
    /* @BEGIN */
    const Location *loc = &gs->locations[gs->current];

    if (gs->current == BASE_INDEX) {
        printf("Nachadzate sa na zakladni.\n");
    } else {
        printf("Nachadzate sa: %s (%s), stav: %s, nebezpecenstvo: %s\n",
               loc->name, terrain_name(loc->terrain),
               state_name(loc->state), hazard_name(loc->hazard));
    }
    if (loc->survivors > 0) {
        printf("Prezivsi na mieste: %d (z toho zraneni: %d)\n",
               loc->survivors, loc->injured);
    }
    print_directions(gs);
    /* @END */
}

/* @TASK krystof print_directions: vypis smerov, zablokovane s oznacenim */
void print_directions(const GameState *gs)
{
    /* @BEGIN */
    const Location *loc = &gs->locations[gs->current];
    int d, next;

    printf("Dostupne smery:\n");
    for (d = 0; d < NUM_DIRECTIONS; d++) {
        next = loc->neighbors[d];
        if (next == NO_LOCATION) {
            continue;
        }
        printf("  %d %-6s -> %s%s\n", d + 1, direction_name((Direction)d),
               gs->locations[next].name,
               loc->blocked[d] ? " (ZABLOKOVANE)" : "");
    }
    /* @END */
}

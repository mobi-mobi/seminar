/*
 * Subor:     team.c
 * Ucel:      vozidlo, zasoby, sily timu, oprava a koniec hry
 * Vlastnik:  Ondrej (palivo), Krystof (zasoby), Matej (oprava), Michal (koniec hry)
 * Tyzden:    4 - 5
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "team.h"

/* @TASK ondrej 4 fuel_cost: spotreba paliva podla terenu a stavu miesta */
int fuel_cost(const Location *loc)
{
    /* @BEGIN */
    int fuel = FUEL_ROAD;                 /* cesta a zakladna */

    if (loc->terrain == TERRAIN_VILLAGE) {
        fuel = FUEL_VILLAGE;
    } else if (loc->terrain == TERRAIN_FOREST) {
        fuel = FUEL_FOREST;
    } else if (loc->terrain == TERRAIN_RIVER) {
        fuel = FUEL_RIVER;
    } else if (loc->terrain == TERRAIN_MOUNTAIN) {
        fuel = FUEL_MOUNTAIN;
    }
    if (loc->state == DAMAGED) {
        fuel += DAMAGED_FUEL;
    } else if (loc->state == DANGEROUS) {
        fuel += DANGEROUS_FUEL;
    }
    if (loc->hazard == HAZARD_LANDSLIDE) {
        fuel += LANDSLIDE_FUEL;
    }
    return fuel;
    /* @END */
}

/* @TASK ondrej 4 wear_cost: opotrebenie vozidla podla terenu a stavu miesta */
int wear_cost(const Location *loc)
{
    /* @BEGIN */
    int wear = WEAR_ROAD;

    if (loc->terrain == TERRAIN_VILLAGE) {
        wear = WEAR_VILLAGE;
    } else if (loc->terrain == TERRAIN_FOREST) {
        wear = WEAR_FOREST;
    } else if (loc->terrain == TERRAIN_RIVER) {
        wear = WEAR_RIVER;
    } else if (loc->terrain == TERRAIN_MOUNTAIN) {
        wear = WEAR_MOUNTAIN;
    }
    if (loc->state == DAMAGED) {
        wear += DAMAGED_WEAR;
    } else if (loc->state == DANGEROUS) {
        wear += DANGEROUS_WEAR;
    }
    if (loc->hazard == HAZARD_BROKEN_ROAD) {
        wear += BROKEN_ROAD_WEAR;
    }
    return wear + rand_range(0, 1);
    /* @END */
}

/* @TASK ondrej 4 vehicle_can_drive: moze vozidlo ist a ma dost paliva? */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed)
{
    /* @BEGIN */
    return !vehicle->broken && vehicle->condition > 0 && vehicle->fuel >= fuel_needed;
    /* @END */
}

/* @TASK krystof 4 advance_turn: spotreba vody a jedla, strata sil pri nedostatku */
void advance_turn(GameState *gs, int count)
{
    /* @BEGIN */
    int i;
    Team *team = &gs->team;

    for (i = 0; i < count; i++) {
        gs->steps++;
        if (team->water > 0) {
            team->water--;                   /* voda -1 kazdy krok */
        }
        if (gs->steps % 2 == 0 && team->food > 0) {
            team->food--;                    /* jedlo -1 kazdy druhy krok */
        }
        if (team->water == 0 || team->food == 0) {
            team->strength = clamp(team->strength - HUNGER_STRENGTH, 0, 100);
        }
    }
    /* @END */
}

/* @TASK krystof 4 print_warnings: upozornenia na nizke zasoby */
void print_warnings(const GameState *gs)
{
    /* @BEGIN */
    if (gs->team.water <= LOW_SUPPLY) {
        printf("POZOR: Zasoby vody su takmer vycerpane.\n");
    }
    if (gs->team.food <= LOW_SUPPLY) {
        printf("POZOR: Zasoby jedla su takmer vycerpane.\n");
    }
    if (gs->team.medkit <= LOW_SUPPLY) {
        printf("POZOR: Zdravotnickeho materialu je malo.\n");
    }
    if (gs->vehicle.fuel <= LOW_SUPPLY) {
        printf("POZOR: Palivo je takmer minute.\n");
    }
    if (gs->team.water == 0 || gs->team.food == 0) {
        printf("Bez vody alebo jedla tim kazdym krokom slabne (-%d %% sil).\n", HUNGER_STRENGTH);
    }
    /* @END */
}

/* @TASK matej 4 repair_vehicle: oprava vozidla za opravarensky material */
int repair_vehicle(GameState *gs)
{
    /* @BEGIN */
    Vehicle *v = &gs->vehicle;

    if (!v->broken && v->condition >= 100) {
        printf("Vozidlo je v poriadku, oprava nie je potrebna.\n");
        return 0;
    }
    if (gs->team.repair_kit < REPAIR_COST) {
        printf("Nemate dost opravarenskeho materialu (treba %d).\n", REPAIR_COST);
        return 0;
    }
    gs->team.repair_kit -= REPAIR_COST;
    advance_turn(gs, 1);
    if (v->broken && !chance(REPAIR_BROKEN_CHANCE)) {
        printf("Oprava sa nepodarila, material sa minul. Motor stale nejde.\n");
        return 0;
    }
    v->broken = 0;
    v->condition = clamp(v->condition + REPAIR_AMOUNT, 0, 100);
    printf("Oprava sa podarila. Stav vozidla: %d %%.\n", v->condition);
    return 1;
    /* @END */
}

/* Moze tim este niekam ist? Vozidlom alebo pesky po volnej ceste,
 * alebo aspon opravit nepojazdne vozidlo. */
static int team_can_continue(const GameState *gs)
{
    const Location *here = &gs->locations[gs->current];
    int d, next;

    for (d = 0; d < 4; d++) {
        next = here->neighbors[d];
        if (next != NO_ROAD && !here->blocked[d]
            && (vehicle_can_drive(&gs->vehicle, fuel_cost(&gs->locations[next]))
                || gs->team.strength > WALK_STRENGTH)) {
            return 1;
        }
    }
    return gs->team.repair_kit >= REPAIR_COST
           && (gs->vehicle.broken || gs->vehicle.condition == 0);
}

/* Poradie je dolezite: uspech ma prednost pred vsetkymi neuspechmi. */
GameResult check_game_over(const GameState *gs)
{
    if (gs->current == BASE && gs->rescued >= 1) {
        return SUCCESS;
    }
    if (gs->result == ABORTED) {
        return ABORTED;
    }
    if (gs->team.strength <= 0) {
        return EXHAUSTED;
    }
    if (gs->steps > MAX_STEPS) {
        return TIME_LIMIT;
    }
    if (!team_can_continue(gs)) {
        return STUCK;
    }
    return RUNNING;
}

/*
 * Subor:     movement.c
 * Ucel:      zaciatok hry a pravidla presunu medzi lokaciami (bez vypisov)
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#include <string.h>
#include "rescue.h"
#include "map.h"
#include "vehicle.h"
#include "supplies.h"
#include "movement.h"

void init_game(GameState *gs, unsigned int seed)
{
    memset(gs, 0, sizeof *gs);
    gs->seed = seed;
    gs->team.water = START_WATER;
    gs->team.food = START_FOOD;
    gs->team.medkit = START_MEDKIT;
    gs->team.repair_kit = START_REPAIR_KIT;
    gs->team.strength = START_STRENGTH;
    gs->vehicle.fuel = START_FUEL;
    gs->vehicle.condition = START_CONDITION;
    gs->vehicle.broken = 0;
    init_map(gs);
    gs->current = BASE_INDEX;
    gs->previous = BASE_INDEX;
    gs->event_cooldown = 0;
    gs->result = RESULT_RUNNING;
}

int can_walk(const Team *team)
{
    return team->strength > WALK_STRENGTH_COST;
}

int apply_arrival_hazard(GameState *gs)
{
    if (gs->locations[gs->current].hazard == HAZARD_FIRE) {
        lose_strength(&gs->team, HAZARD_FIRE_STRENGTH);
        return HAZARD_FIRE_STRENGTH;
    }
    return 0;
}

void return_to_previous(GameState *gs)
{
    int here = gs->current;

    gs->current = gs->previous;
    gs->previous = here;
}

/* Presun: najprv sa overi, ci cesta existuje a nie je zablokovana.
 * Potom sa ide vozidlom, ak je pojazdne a ma dost paliva, inak pesky.
 * Nic sa nemeni, kym nie je iste, ze presun sa da spravit. */
MoveResult game_move(GameState *gs, Direction dir)
{
    const Location *here = &gs->locations[gs->current];
    int dest = here->neighbors[dir];
    MoveResult result;

    if (dest == NO_LOCATION) {
        return MOVE_NO_ROAD;
    }
    if (here->blocked[dir]) {
        return MOVE_BLOCKED;
    }
    if (vehicle_can_drive(&gs->vehicle, fuel_cost(&gs->locations[dest]))) {
        gs->vehicle.fuel -= fuel_cost(&gs->locations[dest]);
        damage_vehicle(&gs->vehicle, wear_cost(&gs->locations[dest]));
        game_advance_turn(gs, 1);
        result = MOVE_DROVE;
    } else if (can_walk(&gs->team)) {
        lose_strength(&gs->team, WALK_STRENGTH_COST);
        game_advance_turn(gs, WALK_STEPS);
        result = MOVE_WALKED;
    } else {
        return MOVE_TOO_WEAK;
    }
    gs->previous = gs->current;
    gs->current = dest;
    return result;
}

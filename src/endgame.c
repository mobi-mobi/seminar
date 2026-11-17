/*
 * Subor:     endgame.c
 * Ucel:      vyhodnotenie konca hry
 * Vlastnik:  Michal
 * Tyzden:    5
 */
#include "rescue.h"
#include "vehicle.h"
#include "movement.h"
#include "endgame.h"

int can_leave_by(const GameState *gs, Direction dir)
{
    const Location *here = &gs->locations[gs->current];
    int next = here->neighbors[dir];

    if (next == NO_LOCATION) {
        return 0;
    }
    if (here->blocked[dir]) {
        return gs->team.strength > CLEAR_STRENGTH;
    }
    return vehicle_can_drive(&gs->vehicle, fuel_cost(&gs->locations[next]))
           || can_walk(&gs->team);
}

/* Pokazene vozidlo, ktore sa da opravit a potom by niekam doslo. */
static int repair_would_help(const GameState *gs)
{
    const Location *here = &gs->locations[gs->current];
    int d, next;

    if (!gs->vehicle.broken || gs->team.repair_kit < REPAIR_COST) {
        return 0;
    }
    for (d = 0; d < NUM_DIRECTIONS; d++) {
        next = here->neighbors[d];
        if (next != NO_LOCATION && !here->blocked[d]
            && gs->vehicle.fuel >= fuel_cost(&gs->locations[next])) {
            return 1;
        }
    }
    return 0;
}

int team_can_continue(const GameState *gs)
{
    int d;

    for (d = 0; d < NUM_DIRECTIONS; d++) {
        if (can_leave_by(gs, (Direction)d)) {
            return 1;
        }
    }
    return repair_would_help(gs);
}

int fuel_is_short(const GameState *gs)
{
    const Location *here = &gs->locations[gs->current];
    int d, next, open_roads = 0;

    if (gs->vehicle.broken || gs->vehicle.condition <= 0) {
        return 0;
    }
    for (d = 0; d < NUM_DIRECTIONS; d++) {
        next = here->neighbors[d];
        if (next == NO_LOCATION || here->blocked[d]) {
            continue;
        }
        open_roads++;
        if (gs->vehicle.fuel >= fuel_cost(&gs->locations[next])) {
            return 0;
        }
    }
    return open_roads > 0;   /* bez volnej cesty to nie je palivo, ale uviaznutie */
}

GameResult check_game_over(const GameState *gs)
{
    if (gs->current == BASE_INDEX && gs->stats.rescued >= 1) {
        return RESULT_SUCCESS;
    }
    if (gs->result == RESULT_ABORTED) {
        return RESULT_ABORTED;
    }
    if (gs->vehicle.condition <= 0) {
        return RESULT_VEHICLE_DESTROYED;
    }
    if (gs->team.strength <= 0) {
        return RESULT_EXHAUSTED;
    }
    if (gs->stats.steps > MAX_STEPS) {
        return RESULT_TIME_LIMIT;
    }
    if (!team_can_continue(gs)) {
        return fuel_is_short(gs) ? RESULT_NO_FUEL : RESULT_STUCK;
    }
    return RESULT_RUNNING;
}

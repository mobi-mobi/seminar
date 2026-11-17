/*
 * Subor:     events.c
 * Ucel:      vyber nahodnej udalosti, odpocet po udalosti, zemetrasenie
 * Vlastnik:  Michal
 * Tyzden:    6
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "vehicle.h"
#include "display.h"
#include "event_landslide.h"
#include "event_engine.h"
#include "events.h"

#define MAX_ROADS (MAX_LOCATIONS * NUM_DIRECTIONS)

int event_should_happen(GameState *gs)
{
    if (gs->event_cooldown > 0) {
        gs->event_cooldown--;
        return 0;
    }
    return chance(EVENT_CHANCE);
}

EventType pick_event(const GameState *gs)
{
    int total = WEIGHT_LANDSLIDE + WEIGHT_EARTHQUAKE;
    int r;

    if (!gs->vehicle.broken) {
        total += WEIGHT_ENGINE;
    }
    r = rand_range(1, total);
    if (r <= WEIGHT_LANDSLIDE) {
        return EVENT_LANDSLIDE;
    }
    if (r <= WEIGHT_LANDSLIDE + WEIGHT_EARTHQUAKE) {
        return EVENT_EARTHQUAKE;
    }
    return EVENT_ENGINE;
}

int quake_damage_vehicle(GameState *gs)
{
    int damage = rand_range(QUAKE_WEAR_MIN, QUAKE_WEAR_MAX);

    damage_vehicle(&gs->vehicle, damage);
    return damage;
}

/* Spise vsetky volne cesty (kazdu iba raz: z mensieho indexu na vacsi)
 * a jednu nahodnu zablokuje v oboch smeroch. */
int quake_block_road(GameState *gs, int *loc, int *dir)
{
    int cand_loc[MAX_ROADS];
    int cand_dir[MAX_ROADS];
    int count = 0;
    int i, d, next, pick;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < NUM_DIRECTIONS; d++) {
            next = gs->locations[i].neighbors[d];
            if (next > i && !gs->locations[i].blocked[d]) {
                cand_loc[count] = i;
                cand_dir[count] = d;
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    pick = rand_range(0, count - 1);
    *loc = cand_loc[pick];
    *dir = cand_dir[pick];
    map_set_blocked(gs, *loc, (Direction)*dir, 1);
    return 1;
}

int quake_worsen_location(GameState *gs)
{
    int idx;
    Location *loc;

    if (!chance(QUAKE_WORSEN_CHANCE) || gs->location_count < 2) {
        return NO_LOCATION;
    }
    idx = rand_range(1, gs->location_count - 1);   /* zakladna sa nemeni */
    loc = &gs->locations[idx];
    if (loc->state == STATE_DANGEROUS) {
        return NO_LOCATION;                           /* horsie to uz nejde */
    }
    loc->state = (LocationState)(loc->state + 1);
    if (loc->hazard == HAZARD_NONE) {
        loc->hazard = random_hazard(loc->state);
    }
    return idx;
}

void handle_earthquake(GameState *gs)
{
    int loc, dir, worse;
    int damage = quake_damage_vehicle(gs);

    printf("\n!!! Zem sa zacina znovu triast !!!\n");
    printf("Vozidlo bolo poskodene o %d %% (stav %d %%).\n",
           damage, gs->vehicle.condition);
    if (quake_block_road(gs, &loc, &dir)) {
        printf("Cesta z %s na %s (%s) je teraz neprejazdna.\n",
               gs->locations[loc].name, direction_name((Direction)dir),
               gs->locations[gs->locations[loc].neighbors[dir]].name);
    }
    worse = quake_worsen_location(gs);
    if (worse != NO_LOCATION) {
        printf("Lokacia %s je teraz %s (nebezpecenstvo: %s).\n",
               gs->locations[worse].name, state_name(gs->locations[worse].state),
               hazard_name(gs->locations[worse].hazard));
    }
}

void run_random_event(GameState *gs)
{
    if (!event_should_happen(gs)) {
        return;
    }
    gs->stats.events++;
    gs->event_cooldown = EVENT_COOLDOWN;
    switch (pick_event(gs)) {
    case EVENT_LANDSLIDE:
        handle_landslide(gs);
        break;
    case EVENT_EARTHQUAKE:
        handle_earthquake(gs);
        break;
    case EVENT_ENGINE:
        handle_engine_failure(gs);
        break;
    case EVENT_NONE:
        break;
    }
}

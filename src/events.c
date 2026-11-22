/*
 * Subor:     events.c
 * Ucel:      nahodne udalosti: zosuv pody, zemetrasenie, porucha motora
 * Vlastnik:  Michal (vyber, zemetrasenie), Ondrej (zosuv), Krystof (porucha)
 * Tyzden:    6
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "map.h"
#include "team.h"
#include "events.h"

void run_random_event(GameState *gs)
{
    int total = WEIGHT_LANDSLIDE + WEIGHT_EARTHQUAKE;
    int r;

    if (gs->event_pause > 0) {           /* po udalosti dva presuny pokoj */
        gs->event_pause--;
        return;
    }
    if (!chance(EVENT_CHANCE)) {
        return;
    }
    gs->events++;
    gs->event_pause = EVENT_PAUSE;
    if (!gs->vehicle.broken) {
        total += WEIGHT_ENGINE;          /* porucha iba ked motor este ide */
    }
    r = rand_range(1, total);
    if (r <= WEIGHT_LANDSLIDE) {
        landslide(gs);
    } else if (r <= WEIGHT_LANDSLIDE + WEIGHT_EARTHQUAKE) {
        earthquake(gs);
    } else {
        engine_failure(gs);
    }
}

/* Zablokuje nahodnu volnu cestu, ale iba taku, po ktorej zablokovani je mapa
 * stale suvisla: tim nikdy nezostane odrezany (riziko zo zadania). */
static int block_random_road(GameState *gs)
{
    int from[MAX_LOCATIONS * 4], dirs[MAX_LOCATIONS * 4];
    int count = 0, i, d, k, start, c;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < 4; d++) {
            if (gs->locations[i].neighbors[d] > i && !gs->locations[i].blocked[d]) {
                from[count] = i;               /* kazda cesta iba raz */
                dirs[count] = d;
                count++;
            }
        }
    }
    start = rand_range(0, count - 1);
    for (k = 0; k < count; k++) {
        c = (start + k) % count;
        set_blocked(gs, from[c], (Direction)dirs[c], 1);
        if (map_is_connected(gs)) {
            printf("Cesta medzi %s a %s je teraz neprejazdna.\n", gs->locations[from[c]].name,
                   gs->locations[gs->locations[from[c]].neighbors[dirs[c]]].name);
            return 1;
        }
        set_blocked(gs, from[c], (Direction)dirs[c], 0);   /* odrezala by miesto: spat */
    }
    return 0;
}

/* Zhorsi stav prveho miesta, ktore este nie je nebezpecne (od nahodneho, nie zakladna). */
static void worsen_location(GameState *gs)
{
    int start = rand_range(1, gs->location_count - 1), k;
    Location *loc;

    for (k = 0; k < gs->location_count - 1; k++) {
        loc = &gs->locations[1 + (start - 1 + k) % (gs->location_count - 1)];
        if (loc->state != DANGEROUS) {
            loc->state = (LocationState)(loc->state + 1);
            if (loc->hazard == HAZARD_NONE) {
                loc->hazard = (Hazard)rand_range(HAZARD_BROKEN_ROAD, HAZARD_LANDSLIDE);
            }
            printf("Miesto %s je teraz v horsom stave.\n", loc->name);
            return;
        }
    }
}

/* Ak sa ziadna cesta zablokovat neda, miesto sa zhorsi vzdy, aby sa oblast zmenila. */
void earthquake(GameState *gs)
{
    int damage = rand_range(QUAKE_WEAR_MIN, QUAKE_WEAR_MAX);

    printf("\n!!! Zem sa zacina znovu triast !!!\n");
    gs->vehicle.condition = clamp(gs->vehicle.condition - damage, 0, 100);
    printf("Vozidlo bolo poskodene o %d %% (stav %d %%).\n", damage, gs->vehicle.condition);
    if (!block_random_road(gs) || chance(QUAKE_WORSEN_CHANCE)) {
        worsen_location(gs);
    }
}

/* @TASK ondrej 6 landslide: zosuv pody a rozhodnutie hraca */
void landslide(GameState *gs)
{
    /* @BEGIN */
    int choice;

    printf("\n!!! Zosuv pody! Cesta pred vami je zablokovana. !!!\n");
    printf("  1 - obist (%d paliva, -%d %% vozidla, sanca %d %%)\n", DETOUR_FUEL, DETOUR_WEAR, DETOUR_CHANCE);
    printf("  2 - odstranit (%d kroky, -%d %% sil, sanca %d %%)\n", CLEAR_STEPS, CLEAR_STRENGTH, CLEAR_CHANCE);
    printf("  3 - vratit sa (%d paliva, bez vozidla pesky)\n", RETREAT_FUEL);
    choice = get_user_choice(1, 3);
    while (choice == 1 && !vehicle_can_drive(&gs->vehicle, DETOUR_FUEL)) {
        printf("Obist sa neda: vozidlo nejde alebo nema dost paliva.\n");
        choice = get_user_choice(1, 3);
    }
    if (choice == 1) {
        gs->vehicle.fuel -= DETOUR_FUEL;
        gs->vehicle.condition = clamp(gs->vehicle.condition - DETOUR_WEAR, 0, 100);
        advance_turn(gs, 1);
        if (chance(DETOUR_CHANCE)) {
            printf("Prekazku ste obisli.\n");
            gs->crises++;
            return;
        }
        gs->vehicle.condition = clamp(gs->vehicle.condition - DETOUR_FAIL_WEAR, 0, 100);
        printf("Obchadzka sa nepodarila, vozidlo sa poskodilo.\n");
    } else if (choice == 2) {
        gs->team.strength = clamp(gs->team.strength - CLEAR_STRENGTH, 0, 100);
        advance_turn(gs, CLEAR_STEPS);
        if (chance(CLEAR_CHANCE)) {
            printf("Prekazku ste odstranili.\n");
            gs->crises++;
            return;
        }
        printf("Prekazku sa nepodarilo odstranit.\n");
    } else if (vehicle_can_drive(&gs->vehicle, RETREAT_FUEL)) {
        gs->vehicle.fuel -= RETREAT_FUEL;
        advance_turn(gs, 1);
    } else {
        gs->team.strength = clamp(gs->team.strength - WALK_STRENGTH, 0, 100);
        advance_turn(gs, WALK_STEPS);
    }
    gs->current = gs->previous;          /* neuspech alebo navrat: spat, odkial tim prisiel */
    printf("Vratili ste sa na: %s.\n", gs->locations[gs->current].name);
    /* @END */
}

/* @TASK krystof 6 engine_failure: porucha motora a rozhodnutie hraca */
void engine_failure(GameState *gs)
{
    /* @BEGIN */
    int damage = rand_range(ENGINE_WEAR_MIN, ENGINE_WEAR_MAX);

    gs->vehicle.condition = clamp(gs->vehicle.condition - damage, 1, 100);   /* aspon 1 % */
    gs->vehicle.broken = 1;
    printf("\n!!! Motor prestal fungovat! Stav vozidla -%d %% (%d %%). !!!\n",
           damage, gs->vehicle.condition);
    printf("Mate %d opravarenskeho materialu. Co urobite?\n", gs->team.repair_kit);
    printf("  1 - pokusit sa vozidlo opravit (%d materialu, sanca %d %%)\n", REPAIR_COST, REPAIR_BROKEN_CHANCE);
    printf("  2 - pokracovat pesky (-%d %% sil a %d kroky za presun)\n", WALK_STRENGTH, WALK_STEPS);
    printf("  3 - prerusit vypravu\n");
    switch (get_user_choice(1, 3)) {
    case 1:
        if (repair_vehicle(gs)) {
            gs->crises++;
        }
        break;
    case 2:
        printf("Pokracujete pesky. Vozidlo mozete opravit neskor (volba 5).\n");
        break;
    default:
        gs->result = ABORTED;
        break;
    }
    /* @END */
}

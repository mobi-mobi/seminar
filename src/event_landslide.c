/*
 * Subor:     event_landslide.c
 * Ucel:      zosuv pody a odstranovanie prekazok
 * Vlastnik:  Ondrej
 * Tyzden:    6
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "vehicle.h"
#include "supplies.h"
#include "movement.h"
#include "event_landslide.h"

/* @TASK ondrej can_detour: da sa zosuv obist vozidlom? */
int can_detour(const GameState *gs)
{
    /* @BEGIN */
    return vehicle_can_drive(&gs->vehicle, DETOUR_FUEL);
    /* @END */
}

/* @TASK ondrej landslide_detour: obidenie zosuvu vozidlom */
int landslide_detour(GameState *gs)
{
    /* @BEGIN */
    gs->vehicle.fuel -= DETOUR_FUEL;
    damage_vehicle(&gs->vehicle, DETOUR_WEAR);
    game_advance_turn(gs, 1);
    if (chance(DETOUR_CHANCE)) {
        gs->stats.crises++;
        return 1;
    }
    damage_vehicle(&gs->vehicle, DETOUR_FAIL_WEAR);
    return_to_previous(gs);
    return 0;
    /* @END */
}

/* @TASK ondrej clear_obstacle: odstranenie prekazky z cesty */
int clear_obstacle(GameState *gs)
{
    /* @BEGIN */
    lose_strength(&gs->team, CLEAR_STRENGTH);
    game_advance_turn(gs, CLEAR_STEPS);
    if (chance(CLEAR_CHANCE)) {
        gs->stats.crises++;
        return 1;
    }
    return 0;
    /* @END */
}

/* @TASK ondrej landslide_retreat: navrat na predchadzajucu lokaciu */
void landslide_retreat(GameState *gs)
{
    /* @BEGIN */
    if (vehicle_can_drive(&gs->vehicle, RETREAT_FUEL)) {
        gs->vehicle.fuel -= RETREAT_FUEL;
        game_advance_turn(gs, 1);
    } else {
        lose_strength(&gs->team, WALK_STRENGTH_COST);
        game_advance_turn(gs, WALK_STEPS);
    }
    return_to_previous(gs);
    /* @END */
}

/* @TASK ondrej ask_landslide_choice: menu pri zosuve pody */
int ask_landslide_choice(const GameState *gs)
{
    /* @BEGIN */
    int choice;

    printf("Co urobite?\n");
    printf("  1 - pokusit sa prekazku obist (%d paliva, -%d %% vozidla, sanca %d %%)%s\n",
           DETOUR_FUEL, DETOUR_WEAR, DETOUR_CHANCE,
           can_detour(gs) ? "" : " - NEDOSTUPNE");
    printf("  2 - pokusit sa ju odstranit (%d kroky, -%d %% sil, sanca %d %%)\n",
           CLEAR_STEPS, CLEAR_STRENGTH, CLEAR_CHANCE);
    printf("  3 - vratit sa spat (%d paliva, bez vozidla pesky)\n", RETREAT_FUEL);
    for (;;) {
        choice = get_user_choice(LANDSLIDE_DETOUR, LANDSLIDE_RETREAT);
        if (choice != LANDSLIDE_DETOUR || can_detour(gs)) {
            return choice;
        }
        printf("Obist sa neda: vozidlo je nepojazdne alebo nema dost paliva.\n");
    }
    /* @END */
}

/* @TASK ondrej handle_landslide: cely zosuv pody aj s vypisom */
void handle_landslide(GameState *gs)
{
    /* @BEGIN */
    printf("\n!!! Zosuv pody! Cesta pred vami je zablokovana. !!!\n");
    switch (ask_landslide_choice(gs)) {
    case LANDSLIDE_DETOUR:
        if (landslide_detour(gs)) {
            printf("Prekazku ste uspesne obisli.\n");
        } else {
            printf("Obchadzka sa nepodarila, vozidlo sa poskodilo a vratili ste sa spat.\n");
        }
        break;
    case LANDSLIDE_CLEAR:
        if (clear_obstacle(gs)) {
            printf("Prekazku ste odstranili, mozete pokracovat.\n");
        } else {
            printf("Prekazku sa nepodarilo odstranit, vratili ste sa spat.\n");
            return_to_previous(gs);
        }
        break;
    default:
        landslide_retreat(gs);
        printf("Vratili ste sa na predchadzajuce miesto.\n");
        break;
    }
    /* @END */
}

/*
 * Subor:     repair.c
 * Ucel:      oprava vozidla
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "supplies.h"
#include "repair.h"

/* @TASK matej repair_vehicle: oprava vozidla za opravarensky material */
RepairResult repair_vehicle(GameState *gs)
{
    /* @BEGIN */
    Vehicle *v = &gs->vehicle;

    if (!v->broken && v->condition >= MAX_PERCENT) {
        return REPAIR_NOT_NEEDED;
    }
    if (gs->team.repair_kit < REPAIR_COST) {
        return REPAIR_NO_KIT;
    }
    gs->team.repair_kit -= REPAIR_COST;
    game_advance_turn(gs, 1);
    if (v->broken) {
        if (!chance(REPAIR_BROKEN_CHANCE)) {
            return REPAIR_FAILED;       /* material sa minul aj tak */
        }
        v->broken = 0;
    }
    v->condition = clamp(v->condition + REPAIR_AMOUNT, 0, MAX_PERCENT);
    return REPAIR_OK;
    /* @END */
}

/* @TASK matej print_repair_result: vypis vysledku opravy */
void print_repair_result(const GameState *gs, RepairResult result)
{
    /* @BEGIN */
    switch (result) {
    case REPAIR_OK:
        printf("Oprava sa podarila. Stav vozidla: %d %%.\n", gs->vehicle.condition);
        break;
    case REPAIR_FAILED:
        printf("Oprava sa nepodarila, material sa minul. Motor stale nefunguje.\n");
        break;
    case REPAIR_NO_KIT:
        printf("Nemate dost opravarenskeho materialu (treba %d).\n", REPAIR_COST);
        break;
    case REPAIR_NOT_NEEDED:
        printf("Vozidlo je v poriadku, oprava nie je potrebna.\n");
        break;
    }
    /* @END */
}

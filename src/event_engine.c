/*
 * Subor:     event_engine.c
 * Ucel:      porucha motora
 * Vlastnik:  Krystof
 * Tyzden:    6
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "repair.h"
#include "event_engine.h"

/* @TASK krystof engine_failure_start: motor prestane fungovat */
int engine_failure_start(GameState *gs)
{
    /* @BEGIN */
    int damage = rand_range(ENGINE_DAMAGE_MIN, ENGINE_DAMAGE_MAX);

    gs->vehicle.condition = clamp(gs->vehicle.condition - damage,
                                  ENGINE_MIN_CONDITION, MAX_PERCENT);
    gs->vehicle.broken = 1;
    return damage;
    /* @END */
}

/* @TASK krystof ask_engine_choice: menu pri poruche motora */
int ask_engine_choice(const GameState *gs)
{
    /* @BEGIN */
    printf("Mate %d opravarenskeho materialu. Co urobite?\n", gs->team.repair_kit);
    printf("  1 - pokusit sa vozidlo opravit (%d materialu, sanca %d %%)\n",
           REPAIR_COST, REPAIR_BROKEN_CHANCE);
    printf("  2 - pokracovat pesky (-%d %% sil a %d kroky za presun)\n",
           WALK_STRENGTH_COST, WALK_STEPS);
    printf("  3 - prerusit vypravu\n");
    return get_user_choice(ENGINE_REPAIR, ENGINE_ABORT);
    /* @END */
}

/* @TASK krystof handle_engine_failure: cela porucha motora aj s vypisom */
void handle_engine_failure(GameState *gs)
{
    /* @BEGIN */
    RepairResult repair;
    int damage = engine_failure_start(gs);

    printf("\n!!! Motor prestal fungovat! Stav vozidla -%d %% (%d %%). !!!\n",
           damage, gs->vehicle.condition);
    switch (ask_engine_choice(gs)) {
    case ENGINE_REPAIR:
        repair = repair_vehicle(gs);
        print_repair_result(gs, repair);
        if (repair == REPAIR_OK) {
            gs->stats.crises++;
        }
        break;
    case ENGINE_WALK:
        printf("Pokracujete pesky. Vozidlo zostava pokazene, opravit ho mozete volbou 5.\n");
        break;
    default:
        gs->result = RESULT_ABORTED;
        printf("Vyprava je prerusena.\n");
        break;
    }
    /* @END */
}

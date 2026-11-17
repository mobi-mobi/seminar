/*
 * Subor:     supplies.c
 * Ucel:      voda, jedlo, sily timu, kroky a upozornenia
 * Vlastnik:  Krystof
 * Tyzden:    4
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "supplies.h"

/* @TASK krystof lose_strength: znizenie sil timu, najmenej na 0 */
void lose_strength(Team *team, int amount)
{
    /* @BEGIN */
    team->strength = clamp(team->strength - amount, 0, MAX_PERCENT);
    /* @END */
}

/* @TASK krystof advance_one_step: spotreba vody a jedla za jeden krok */
void advance_one_step(GameState *gs)
{
    /* @BEGIN */
    Team *team = &gs->team;

    gs->stats.steps++;
    team->water -= WATER_PER_STEP;
    if (team->water < 0) {
        team->water = 0;
    }
    if (gs->stats.steps % FOOD_EVERY_STEPS == 0) {
        team->food -= FOOD_PER_MEAL;
        if (team->food < 0) {
            team->food = 0;
        }
    }
    if (team->water == 0 || team->food == 0) {
        lose_strength(team, HUNGER_STRENGTH_LOSS);
    }
    /* @END */
}

/* @TASK krystof game_advance_turn: odohranie viacerych krokov */
void game_advance_turn(GameState *gs, int count)
{
    /* @BEGIN */
    int i;

    for (i = 0; i < count; i++) {
        advance_one_step(gs);
    }
    /* @END */
}

/* @TASK krystof supply_is_low: je zasoba nizka? */
int supply_is_low(int amount)
{
    /* @BEGIN */
    return amount <= LOW_SUPPLY_LIMIT;
    /* @END */
}

/* @TASK krystof print_supply_warnings: upozornenia na nizke zasoby */
void print_supply_warnings(const GameState *gs)
{
    /* @BEGIN */
    if (supply_is_low(gs->team.water)) {
        printf("POZOR: Zasoby vody su takmer vycerpane.\n");
    }
    if (supply_is_low(gs->team.food)) {
        printf("POZOR: Zasoby jedla su takmer vycerpane.\n");
    }
    if (supply_is_low(gs->team.medkit)) {
        printf("POZOR: Zdravotnickeho materialu je malo.\n");
    }
    if (supply_is_low(gs->vehicle.fuel)) {
        printf("POZOR: Palivo je takmer minute.\n");
    }
    if (gs->team.water == 0 || gs->team.food == 0) {
        printf("Bez vody alebo jedla tim kazdym krokom slabne (-%d %% sil).\n",
               HUNGER_STRENGTH_LOSS);
    }
    /* @END */
}

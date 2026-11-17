/*
 * Subor:     test_display.c
 * Ucel:      testy prevodov enumov na text
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#include <string.h>
#include "test_framework.h"
#include "rescue.h"
#include "display.h"

int main(void)
{
    CHECK(strcmp(terrain_name(TERRAIN_BASE), "zakladna") == 0, "teren: zakladna");
    CHECK(strcmp(terrain_name(TERRAIN_FOREST), "les") == 0, "teren: les");
    CHECK(strcmp(terrain_name(TERRAIN_MOUNTAIN), "hory") == 0, "teren: hory");
    CHECK(strcmp(state_name(STATE_SAFE), "bezpecna") == 0, "stav: bezpecna");
    CHECK(strcmp(state_name(STATE_DANGEROUS), "nebezpecna") == 0, "stav: nebezpecna");
    CHECK(strcmp(hazard_name(HAZARD_NONE), "ziadne") == 0, "nebezpecenstvo: ziadne");
    CHECK(strcmp(hazard_name(HAZARD_FIRE), "poziar") == 0, "nebezpecenstvo: poziar");
    CHECK(strcmp(direction_name(DIR_NORTH), "sever") == 0, "smer: sever");
    CHECK(strcmp(direction_name(DIR_WEST), "zapad") == 0, "smer: zapad");
    return TEST_SUMMARY();
}

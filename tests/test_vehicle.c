/*
 * Subor:     test_vehicle.c
 * Ucel:      testy spotreby paliva a opotrebenia vozidla
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"
#include "vehicle.h"

static Location make_loc(Terrain terrain, LocationState state, Hazard hazard)
{
    Location loc = { "Test", TERRAIN_ROAD, STATE_SAFE, HAZARD_NONE, 0, 0,
                     { -1, -1, -1, -1 }, { 0, 0, 0, 0 }, 0, 0 };
    loc.terrain = terrain;
    loc.state = state;
    loc.hazard = hazard;
    return loc;
}

static void test_fuel_cost(void)
{
    Location base = make_loc(TERRAIN_BASE, STATE_SAFE, HAZARD_NONE);
    Location road = make_loc(TERRAIN_ROAD, STATE_SAFE, HAZARD_NONE);
    Location village = make_loc(TERRAIN_VILLAGE, STATE_SAFE, HAZARD_NONE);
    Location forest = make_loc(TERRAIN_FOREST, STATE_SAFE, HAZARD_NONE);
    Location river = make_loc(TERRAIN_RIVER, STATE_SAFE, HAZARD_NONE);
    Location mountain = make_loc(TERRAIN_MOUNTAIN, STATE_SAFE, HAZARD_NONE);
    Location damaged = make_loc(TERRAIN_FOREST, STATE_DAMAGED, HAZARD_FIRE);
    Location danger = make_loc(TERRAIN_FOREST, STATE_DANGEROUS, HAZARD_DAMAGED_ROAD);
    Location slide = make_loc(TERRAIN_MOUNTAIN, STATE_DANGEROUS, HAZARD_LANDSLIDE);

    CHECK(fuel_cost(&base) == 5, "palivo: zakladna 5");
    CHECK(fuel_cost(&road) == 5, "palivo: cesta 5");
    CHECK(fuel_cost(&village) == 6, "palivo: dedina 6");
    CHECK(fuel_cost(&forest) == 8, "palivo: les 8");
    CHECK(fuel_cost(&river) == 9, "palivo: rieka 9");
    CHECK(fuel_cost(&mountain) == 12, "palivo: hory 12");
    CHECK(fuel_cost(&damaged) == 10, "palivo: poskodeny les 8 + 2 = 10");
    CHECK(fuel_cost(&danger) == 12, "palivo: nebezpecny les 8 + 4 = 12");
    CHECK(fuel_cost(&slide) == 18, "palivo: nebezpecne hory so zosuvom 12 + 4 + 2 = 18");
}

static void test_wear_cost(void)
{
    Location road = make_loc(TERRAIN_ROAD, STATE_SAFE, HAZARD_NONE);
    Location mountain = make_loc(TERRAIN_MOUNTAIN, STATE_DAMAGED, HAZARD_NONE);
    Location danger = make_loc(TERRAIN_RIVER, STATE_DANGEROUS, HAZARD_DAMAGED_ROAD);
    int i, w, road_ok = 1, mountain_ok = 1, danger_ok = 1;

    init_random(9);
    for (i = 0; i < 200; i++) {
        w = wear_cost(&road);
        road_ok = road_ok && (w == 1 || w == 2);
        w = wear_cost(&mountain);
        mountain_ok = mountain_ok && (w == 5 || w == 6);
        w = wear_cost(&danger);
        danger_ok = danger_ok && (w == 6 || w == 7);
    }
    CHECK(road_ok, "opotrebenie: cesta 1 + nahodnych 0-1");
    CHECK(mountain_ok, "opotrebenie: poskodene hory 4 + 1 + nahodnych 0-1");
    CHECK(danger_ok, "opotrebenie: nebezpecna rieka s poskodenou cestou 3 + 2 + 1 + 0-1");
}

static void test_vehicle_state(void)
{
    Vehicle v = { 50, 10, 0 };

    damage_vehicle(&v, 4);
    CHECK(v.condition == 6, "damage_vehicle: 10 - 4 = 6");
    damage_vehicle(&v, 20);
    CHECK(v.condition == 0, "damage_vehicle: stav neklesne pod 0");
    v.condition = 80;
    CHECK(vehicle_can_drive(&v, 50), "vozidlo s 50 palivom zvladne cestu za 50");
    CHECK(!vehicle_can_drive(&v, 51), "vozidlo s 50 palivom nezvladne cestu za 51");
    v.broken = 1;
    CHECK(!vehicle_can_drive(&v, 5), "pokazene vozidlo nejde");
    v.broken = 0;
    v.fuel = 0;
    CHECK(!vehicle_can_drive(&v, 5), "vozidlo bez paliva nejde (scenar 8)");
}

int main(void)
{
    test_fuel_cost();
    test_wear_cost();
    test_vehicle_state();
    return TEST_SUMMARY();
}

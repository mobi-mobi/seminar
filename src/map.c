/*
 * Subor:     map.c
 * Ucel:      generovanie mapy a presun timu po nej
 * Vlastnik:  Michal
 * Tyzden:    3 - 4
 */
#include <stdio.h>
#include <string.h>
#include "rescue.h"
#include "utils.h"
#include "team.h"
#include "map.h"

#define NUM_NAMES 14

/* posun v mriezke pre smery S, J, V, Z (y rastie smerom na juh) */
static const int DX[4] = { 0, 0, 1, -1 };
static const int DY[4] = { -1, 1, 0, 0 };

static const char *const NAMES[NUM_NAMES] = {
    "Horna Lehota", "Stara Dedina", "Kamenny Most", "Lesna Chata",
    "Sutinova Dolina", "Riecny Brod", "Vysoky Vrch", "Mlynsky Potok",
    "Zelena Luka", "Skalny Priesmyk", "Topolova Alej", "Hlboky Jarok",
    "Vresovisko", "Spaleny Haj"
};

Direction opposite_direction(Direction dir)
{
    if (dir == NORTH) return SOUTH;
    if (dir == SOUTH) return NORTH;
    if (dir == EAST) return WEST;
    return EAST;
}

int neighbor_cell(int x, int y, Direction dir, int *nx, int *ny)
{
    *nx = x + DX[dir];
    *ny = y + DY[dir];
    return *nx >= 0 && *nx < MAP_SIZE && *ny >= 0 && *ny < MAP_SIZE;
}

/* Obojsmerne prepoji lokacie a a b (b je od a v smere dir). */
static void connect(GameState *gs, int a, int b, Direction dir)
{
    gs->locations[a].neighbors[dir] = b;
    gs->locations[b].neighbors[opposite_direction(dir)] = a;
}

void set_blocked(GameState *gs, int loc, Direction dir, int blocked)
{
    int other = gs->locations[loc].neighbors[dir];

    gs->locations[loc].blocked[dir] = blocked;
    gs->locations[other].blocked[opposite_direction(dir)] = blocked;
}

/* Prazdna lokacia na policku (x, y): bez ciest, bez ludi. */
static int add_location(GameState *gs, int x, int y)
{
    int idx = gs->location_count++;
    Location *loc = &gs->locations[idx];
    int d;

    memset(loc, 0, sizeof *loc);
    loc->x = x;
    loc->y = y;
    for (d = 0; d < 4; d++) {
        loc->neighbors[d] = NO_ROAD;
    }
    gs->grid[y][x] = idx;
    return idx;
}

/* Nova lokacia sa pripoji k nahodnej existujucej na volne susedne policko.
 * Najprv sa spisu vsetky moznosti, potom sa jedna vyberie, takze to vzdy skonci
 * a mapa je vzdy suvisla. */
static void add_random_location(GameState *gs)
{
    int from[MAX_LOCATIONS * 4], dirs[MAX_LOCATIONS * 4];
    int count = 0, i, d, nx, ny, pick;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < 4; d++) {
            if (neighbor_cell(gs->locations[i].x, gs->locations[i].y, (Direction)d, &nx, &ny)
                && gs->grid[ny][nx] == NO_ROAD) {
                from[count] = i;
                dirs[count] = d;
                count++;
            }
        }
    }
    pick = rand_range(0, count - 1);
    neighbor_cell(gs->locations[from[pick]].x, gs->locations[from[pick]].y,
                  (Direction)dirs[pick], &nx, &ny);
    connect(gs, from[pick], add_location(gs, nx, ny), (Direction)dirs[pick]);
}

/* Slucky: susedne neprepojene lokacie sa prepoja s pravdepodobnostou 35 %.
 * Kontroluje sa iba vychod a juh, aby sa ziadna dvojica nerata dvakrat. */
static void add_loop_roads(GameState *gs)
{
    int i, k, nx, ny;
    Direction dirs[2] = { EAST, SOUTH };

    for (i = 0; i < gs->location_count; i++) {
        for (k = 0; k < 2; k++) {
            Location *loc = &gs->locations[i];
            if (loc->neighbors[dirs[k]] == NO_ROAD
                && neighbor_cell(loc->x, loc->y, dirs[k], &nx, &ny)
                && gs->grid[ny][nx] != NO_ROAD
                && chance(LOOP_ROAD_CHANCE)) {
                connect(gs, i, gs->grid[ny][nx], dirs[k]);
            }
        }
    }
}

/* Nazov bez opakovania, teren, stav, nebezpecenstvo a prezivsi. */
static void fill_location(Location *loc, int used_names[])
{
    int n = rand_range(0, NUM_NAMES - 1), r;

    while (used_names[n]) {
        n = (n + 1) % NUM_NAMES;              /* najblizsi este nepouzity nazov */
    }
    used_names[n] = 1;
    snprintf(loc->name, NAME_LEN, "%s", NAMES[n]);
    loc->terrain = (Terrain)rand_range(TERRAIN_ROAD, TERRAIN_MOUNTAIN);
    r = rand_range(1, 100);
    if (r <= SAFE_CHANCE) {
        loc->state = SAFE;
        loc->hazard = HAZARD_NONE;          /* bezpecne miesto nema nebezpecenstvo */
    } else {
        loc->state = (r <= SAFE_CHANCE + DAMAGED_CHANCE) ? DAMAGED : DANGEROUS;
        loc->hazard = (Hazard)rand_range(HAZARD_BROKEN_ROAD, HAZARD_LANDSLIDE);
    }
    if (chance(SURVIVOR_CHANCE)) {
        loc->survivors = rand_range(1, SURVIVORS_MAX);
        loc->injured = rand_range(0, loc->survivors);
    }
}

/* Prezivsi musia byt aspon na dvoch miestach: chybajucich doplni lokacia 1 a 2. */
static void ensure_two_groups(GameState *gs)
{
    int i, groups = 0;

    for (i = 1; i < gs->location_count; i++) {
        if (gs->locations[i].survivors > 0) {
            groups++;
        }
    }
    for (i = 1; i < gs->location_count && groups < 2; i++) {
        if (gs->locations[i].survivors == 0) {
            gs->locations[i].survivors = rand_range(1, SURVIVORS_MAX);
            gs->locations[i].injured = rand_range(0, gs->locations[i].survivors);
            groups++;
        }
    }
}

void init_map(GameState *gs)
{
    int used_names[NUM_NAMES] = { 0 };
    int x, y, i, count;

    for (y = 0; y < MAP_SIZE; y++) {
        for (x = 0; x < MAP_SIZE; x++) {
            gs->grid[y][x] = NO_ROAD;
        }
    }
    gs->location_count = 0;
    add_location(gs, MAP_SIZE / 2, MAP_SIZE / 2);          /* zakladna */
    snprintf(gs->locations[BASE].name, NAME_LEN, "%s", "Zakladna");
    count = rand_range(MIN_LOCATIONS, MAX_LOCATIONS);
    while (gs->location_count < count) {
        add_random_location(gs);
    }
    add_loop_roads(gs);
    for (i = 1; i < gs->location_count; i++) {
        fill_location(&gs->locations[i], used_names);
    }
    ensure_two_groups(gs);
    gs->total_survivors = 0;
    for (i = 0; i < gs->location_count; i++) {
        gs->total_survivors += gs->locations[i].survivors;
    }
}

/* Prehladavanie do sirky zo zakladne po volnych cestach, pole queue sluzi ako fronta. */
int map_is_connected(const GameState *gs)
{
    int visited[MAX_LOCATIONS] = { 0 };
    int queue[MAX_LOCATIONS];
    int head = 0, tail = 0, d, next;

    queue[tail++] = BASE;
    visited[BASE] = 1;
    while (head < tail) {
        int cur = queue[head++];
        for (d = 0; d < 4; d++) {
            next = gs->locations[cur].neighbors[d];
            if (next != NO_ROAD && !gs->locations[cur].blocked[d] && !visited[next]) {
                visited[next] = 1;
                queue[tail++] = next;
            }
        }
    }
    return tail == gs->location_count;
}

/* Presun: ak cesta nevedie alebo je zablokovana, nic sa nezmeni.
 * Inak vozidlom (ak ide a ma palivo), alebo pesky (ak tim vladze). */
int move_team(GameState *gs, Direction dir)
{
    int dest = gs->locations[gs->current].neighbors[dir];
    int fuel;

    if (dest == NO_ROAD) {
        printf("Tym smerom cesta nevedie.\n");
        return 0;
    }
    if (gs->locations[gs->current].blocked[dir]) {
        printf("Cesta je zablokovana, zvolte iny smer.\n");
        return 0;
    }
    fuel = fuel_cost(&gs->locations[dest]);
    if (vehicle_can_drive(&gs->vehicle, fuel)) {
        gs->vehicle.fuel -= fuel;
        gs->vehicle.condition = clamp(gs->vehicle.condition - wear_cost(&gs->locations[dest]), 0, 100);
        advance_turn(gs, 1);
        printf("Presunuli ste sa vozidlom: %s.\n", gs->locations[dest].name);
    } else if (gs->team.strength > WALK_STRENGTH) {
        gs->team.strength -= WALK_STRENGTH;
        advance_turn(gs, WALK_STEPS);
        printf("Vozidlo nejde (porucha alebo malo paliva). Tim isiel pesky: %s (-%d %% sil, %d kroky).\n",
               gs->locations[dest].name, WALK_STRENGTH, WALK_STEPS);
    } else {
        printf("Vozidlo nejde a tim nevladze ist pesky.\n");
        return 0;
    }
    gs->previous = gs->current;
    gs->current = dest;
    if (gs->locations[dest].hazard == HAZARD_FIRE) {
        gs->team.strength = clamp(gs->team.strength - FIRE_STRENGTH, 0, 100);
        printf("Na mieste hori! Tim stratil %d %% sil.\n", FIRE_STRENGTH);
    }
    return 1;
}

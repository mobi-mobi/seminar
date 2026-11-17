/*
 * Subor:     map.c
 * Ucel:      generovanie mapy, cesty medzi lokaciami, suvislost
 * Vlastnik:  Michal
 * Tyzden:    3
 */
#include <stdio.h>
#include <string.h>
#include "rescue.h"
#include "utils.h"
#include "map.h"

#define NUM_NAMES 14
#define MAX_CANDIDATES (MAX_LOCATIONS * NUM_DIRECTIONS)

/* posun v mriezke pre smery S, J, V, Z (y rastie smerom na juh) */
static const int DIR_DX[NUM_DIRECTIONS] = { 0, 0, 1, -1 };
static const int DIR_DY[NUM_DIRECTIONS] = { -1, 1, 0, 0 };

static const char *const LOCATION_NAMES[NUM_NAMES] = {
    "Horna Lehota", "Stara Dedina", "Kamenny Most", "Lesna Chata",
    "Sutinova Dolina", "Riecny Brod", "Vysoky Vrch", "Mlynsky Potok",
    "Zelena Luka", "Skalny Priesmyk", "Topolova Alej", "Hlboky Jarok",
    "Vresovisko", "Spaleny Haj"
};

Direction opposite_direction(Direction dir)
{
    switch (dir) {
    case DIR_NORTH: return DIR_SOUTH;
    case DIR_SOUTH: return DIR_NORTH;
    case DIR_EAST:  return DIR_WEST;
    default:        return DIR_EAST;
    }
}

int neighbor_cell(int x, int y, Direction dir, int *nx, int *ny)
{
    *nx = x + DIR_DX[dir];
    *ny = y + DIR_DY[dir];
    return *nx >= 0 && *nx < MAP_SIZE && *ny >= 0 && *ny < MAP_SIZE;
}

void map_connect(GameState *gs, int a, Direction dir)
{
    int nx, ny, b;

    if (!neighbor_cell(gs->locations[a].x, gs->locations[a].y, dir, &nx, &ny)) {
        return;
    }
    b = gs->grid[ny][nx];
    if (b == NO_LOCATION) {
        return;
    }
    gs->locations[a].neighbors[dir] = b;
    gs->locations[b].neighbors[opposite_direction(dir)] = a;
}

void map_set_blocked(GameState *gs, int loc, Direction dir, int blocked)
{
    int other = gs->locations[loc].neighbors[dir];

    if (other == NO_LOCATION) {
        return;
    }
    gs->locations[loc].blocked[dir] = blocked;
    gs->locations[other].blocked[opposite_direction(dir)] = blocked;
}

/* Vytvori prazdnu lokaciu na policku (x, y) a vrati jej index. */
static int map_add_location(GameState *gs, int x, int y)
{
    int idx = gs->location_count;
    Location *loc = &gs->locations[idx];
    int d;

    memset(loc, 0, sizeof *loc);
    loc->x = x;
    loc->y = y;
    for (d = 0; d < NUM_DIRECTIONS; d++) {
        loc->neighbors[d] = NO_LOCATION;
        loc->blocked[d] = 0;
    }
    gs->grid[y][x] = idx;
    gs->location_count++;
    return idx;
}

static void map_clear(GameState *gs)
{
    int x, y;

    for (y = 0; y < MAP_SIZE; y++) {
        for (x = 0; x < MAP_SIZE; x++) {
            gs->grid[y][x] = NO_LOCATION;
        }
    }
    gs->location_count = 0;
}

/* Novu lokaciu pripoji k nahodnej existujucej lokacii na volne susedne policko.
 * Najprv spise vsetkych kandidatov, potom jedneho vyberie: ziadne opakovanie
 * "skusaj, kym sa netrafis", takze slucka je vzdy konecna. */
static void map_add_random_location(GameState *gs)
{
    int cand_loc[MAX_CANDIDATES];
    int cand_dir[MAX_CANDIDATES];
    int count = 0;
    int i, d, nx, ny, pick, idx;

    for (i = 0; i < gs->location_count; i++) {
        for (d = 0; d < NUM_DIRECTIONS; d++) {
            if (neighbor_cell(gs->locations[i].x, gs->locations[i].y,
                              (Direction)d, &nx, &ny)
                && gs->grid[ny][nx] == NO_LOCATION) {
                cand_loc[count] = i;
                cand_dir[count] = d;
                count++;
            }
        }
    }
    if (count == 0) {
        return;                         /* pri mriezke 5x5 a max 10 lokaciach nenastane */
    }
    pick = rand_range(0, count - 1);
    neighbor_cell(gs->locations[cand_loc[pick]].x, gs->locations[cand_loc[pick]].y,
                  (Direction)cand_dir[pick], &nx, &ny);
    idx = map_add_location(gs, nx, ny);
    map_connect(gs, idx, opposite_direction((Direction)cand_dir[pick]));
}

/* Slucky: susedne, este neprepojene lokacie sa prepoja s pravdepodobnostou 35 %.
 * Kontroluje sa iba vychod a juh, aby sa ziadna dvojica nepocitala dvakrat. */
static void map_add_loop_roads(GameState *gs)
{
    int i, k;
    Direction dirs[2] = { DIR_EAST, DIR_SOUTH };
    int nx, ny;

    for (i = 0; i < gs->location_count; i++) {
        for (k = 0; k < 2; k++) {
            Location *loc = &gs->locations[i];
            if (loc->neighbors[dirs[k]] != NO_LOCATION) {
                continue;
            }
            if (!neighbor_cell(loc->x, loc->y, dirs[k], &nx, &ny)
                || gs->grid[ny][nx] == NO_LOCATION) {
                continue;
            }
            if (chance(LOOP_ROAD_CHANCE)) {
                map_connect(gs, i, dirs[k]);
            }
        }
    }
}

/* Kazdej lokacii okrem zakladne priradi nazov z tabulky bez opakovania. */
static void map_assign_names(GameState *gs)
{
    int used[NUM_NAMES] = { 0 };
    int remaining = NUM_NAMES;
    int i, n, r;

    for (i = 1; i < gs->location_count; i++) {
        r = rand_range(0, remaining - 1);   /* r-ty este nepouzity nazov */
        for (n = 0; n < NUM_NAMES; n++) {
            if (!used[n]) {
                if (r == 0) {
                    break;
                }
                r--;
            }
        }
        used[n] = 1;
        remaining--;
        snprintf(gs->locations[i].name, NAME_LEN, "%s", LOCATION_NAMES[n]);
    }
}

LocationState random_state(void)
{
    int r = rand_range(1, 100);

    if (r <= STATE_SAFE_CHANCE) {
        return STATE_SAFE;
    }
    if (r <= STATE_SAFE_CHANCE + STATE_DAMAGED_CHANCE) {
        return STATE_DAMAGED;
    }
    return STATE_DANGEROUS;
}

Hazard random_hazard(LocationState state)
{
    if (state == STATE_SAFE) {
        return HAZARD_NONE;
    }
    return (Hazard)(HAZARD_DAMAGED_ROAD + rand_range(0, NUM_HAZARDS - 1));
}

static void map_assign_properties(GameState *gs)
{
    int i;
    Location *base = &gs->locations[BASE_INDEX];

    snprintf(base->name, NAME_LEN, "%s", "Zakladna");
    base->terrain = TERRAIN_BASE;
    base->state = STATE_SAFE;
    base->hazard = HAZARD_NONE;
    for (i = 1; i < gs->location_count; i++) {
        Location *loc = &gs->locations[i];
        loc->terrain = (Terrain)(TERRAIN_ROAD + rand_range(0, NUM_TERRAINS - 1));
        loc->state = random_state();
        loc->hazard = random_hazard(loc->state);
    }
}

static void place_group(Location *loc)
{
    loc->survivors = rand_range(SURVIVORS_MIN, SURVIVORS_MAX);
    loc->injured = rand_range(0, loc->survivors);
}

int count_survivor_locations(const GameState *gs)
{
    int i, count = 0;

    for (i = 0; i < gs->location_count; i++) {
        if (gs->locations[i].survivors > 0) {
            count++;
        }
    }
    return count;
}

/* Prezivsi na ~65 % lokacii, vzdy aspon na dvoch. Chybajuce skupiny sa doplnia
 * postupne od nahodnej lokacie, takze slucka prejde najviac raz cez mapu. */
static void map_place_survivors(GameState *gs)
{
    int i, k, start;
    int others = gs->location_count - 1;   /* lokacie bez zakladne */

    for (i = 1; i < gs->location_count; i++) {
        if (chance(SURVIVOR_CHANCE)) {
            place_group(&gs->locations[i]);
        }
    }
    start = rand_range(0, others - 1);
    for (k = 0; k < others; k++) {
        if (count_survivor_locations(gs) >= MIN_SURVIVOR_LOCATIONS) {
            break;
        }
        i = 1 + (start + k) % others;
        if (gs->locations[i].survivors == 0) {
            place_group(&gs->locations[i]);
        }
    }
    gs->stats.total_survivors = 0;
    for (i = 0; i < gs->location_count; i++) {
        gs->stats.total_survivors += gs->locations[i].survivors;
    }
}

void init_map(GameState *gs)
{
    int i, count;
    int center = MAP_SIZE / 2;

    map_clear(gs);
    count = rand_range(MIN_LOCATIONS, MAX_LOCATIONS);
    map_add_location(gs, center, center);          /* zakladna = index 0 */
    for (i = 1; i < count; i++) {
        map_add_random_location(gs);
    }
    map_add_loop_roads(gs);
    map_assign_names(gs);
    map_assign_properties(gs);
    map_place_survivors(gs);
}

/* Prehladavanie do sirky zo zakladne. Pole queue sluzi ako fronta. */
int map_is_connected(const GameState *gs)
{
    int visited[MAX_LOCATIONS] = { 0 };
    int queue[MAX_LOCATIONS];
    int head = 0, tail = 0, found = 1;
    int d, next;

    queue[tail++] = BASE_INDEX;
    visited[BASE_INDEX] = 1;
    while (head < tail) {
        int cur = queue[head++];
        for (d = 0; d < NUM_DIRECTIONS; d++) {
            next = gs->locations[cur].neighbors[d];
            if (next != NO_LOCATION && !visited[next]) {
                visited[next] = 1;
                queue[tail++] = next;
                found++;
            }
        }
    }
    return found == gs->location_count;
}

/*
 * Subor:     rescue.h
 * Ucel:      vsetky konstanty a struktury hry
 * Vlastnik:  Michal + Krystof
 * Tyzden:    2
 */
#ifndef RESCUE_H
#define RESCUE_H

/* ---------- Mapa ---------- */
#define MAP_SIZE             5      /* mriezka 5 x 5 */
#define MIN_LOCATIONS        6
#define MAX_LOCATIONS        10
#define BASE                 0      /* zakladna je vzdy lokacia 0 */
#define NO_ROAD              (-1)   /* cesta neexistuje / prazdne policko */
#define NAME_LEN             24
#define LOOP_ROAD_CHANCE     35     /* % sanca na cestu medzi susedmi */
#define SAFE_CHANCE          40     /* % bezpecna lokacia */
#define DAMAGED_CHANCE       35     /* % poskodena, zvysok nebezpecna */

/* ---------- Prezivsi ---------- */
#define SURVIVOR_CHANCE      65     /* % lokacii s prezivsimi */
#define SURVIVORS_MAX        4      /* 1 az 4 ludia na mieste */
#define MEDKIT_PER_INJURED   2

/* ---------- Zaciatok ---------- */
#define START_FUEL           100
#define START_WATER          20
#define START_FOOD           10
#define START_MEDKIT         15
#define START_REPAIR_KIT     10

/* ---------- Pohyb ---------- */
#define FUEL_ROAD            5      /* aj zakladna */
#define FUEL_VILLAGE         6
#define FUEL_FOREST          8
#define FUEL_RIVER           9
#define FUEL_MOUNTAIN        12
#define WEAR_ROAD            1
#define WEAR_VILLAGE         1
#define WEAR_FOREST          2
#define WEAR_RIVER           3
#define WEAR_MOUNTAIN        4
#define DAMAGED_FUEL         2      /* poskodene miesto: +2 paliva */
#define DAMAGED_WEAR         1
#define DANGEROUS_FUEL       4      /* nebezpecne miesto: +4 paliva */
#define DANGEROUS_WEAR       2
#define FIRE_STRENGTH        5      /* poziar: -5 % sil pri prichode */
#define LANDSLIDE_FUEL       2      /* zosuv na mieste: +2 paliva */
#define BROKEN_ROAD_WEAR     1      /* poskodena cesta: +1 % opotrebenia */
#define WALK_STRENGTH        10     /* pesky: -10 % sil */
#define WALK_STEPS           2      /* pesky: 2 kroky */

/* ---------- Kroky ---------- */
#define HUNGER_STRENGTH      20     /* bez vody alebo jedla -20 % sil za krok */
#define LOW_SUPPLY           5      /* upozornenie pri 5 a menej */
#define MAX_STEPS            200

/* ---------- Oprava ---------- */
#define REPAIR_COST          3
#define REPAIR_AMOUNT        20
#define REPAIR_BROKEN_CHANCE 75

/* ---------- Nahodne udalosti ---------- */
#define EVENT_CHANCE         30
#define EVENT_PAUSE          2      /* po udalosti 2 presuny bez udalosti */
#define WEIGHT_LANDSLIDE     40
#define WEIGHT_EARTHQUAKE    25
#define WEIGHT_ENGINE        35
#define DETOUR_FUEL          6
#define DETOUR_WEAR          4
#define DETOUR_CHANCE        70
#define DETOUR_FAIL_WEAR     8
#define CLEAR_STEPS          2
#define CLEAR_STRENGTH       10
#define CLEAR_CHANCE         60
#define RETREAT_FUEL         4
#define QUAKE_WEAR_MIN       8
#define QUAKE_WEAR_MAX       20
#define QUAKE_WORSEN_CHANCE  60
#define ENGINE_WEAR_MIN      5
#define ENGINE_WEAR_MAX      15

/* ---------- Enumy ---------- */
typedef enum { NORTH, SOUTH, EAST, WEST } Direction;

typedef enum {
    TERRAIN_BASE, TERRAIN_ROAD, TERRAIN_VILLAGE,
    TERRAIN_FOREST, TERRAIN_RIVER, TERRAIN_MOUNTAIN
} Terrain;

typedef enum { SAFE, DAMAGED, DANGEROUS } LocationState;

typedef enum { HAZARD_NONE, HAZARD_BROKEN_ROAD, HAZARD_FIRE, HAZARD_LANDSLIDE } Hazard;

typedef enum {
    RUNNING,        /* hra bezi */
    SUCCESS,        /* tim je na zakladni so zachranenymi */
    ABORTED,        /* hrac vypravu prerusil */
    EXHAUSTED,      /* sily timu klesli na 0 */
    STUCK,          /* tim nemoze pokracovat vozidlom ani pesky */
    TIME_LIMIT      /* viac ako MAX_STEPS krokov */
} GameResult;

/* ---------- Struktury ---------- */
typedef struct {
    char name[NAME_LEN];
    Terrain terrain;
    LocationState state;
    Hazard hazard;
    int x, y;              /* poloha v mriezke */
    int neighbors[4];      /* index suseda na S, J, V, Z alebo NO_ROAD */
    int blocked[4];        /* 1 = cesta je zablokovana */
    int survivors;         /* vsetci ludia na mieste */
    int injured;           /* z toho zraneni */
} Location;

typedef struct {
    int water;
    int food;
    int medkit;
    int repair_kit;
    int strength;          /* 0 - 100 % */
} Team;

typedef struct {
    int fuel;
    int condition;         /* 0 - 100 % */
    int broken;            /* 1 = porucha motora */
} Vehicle;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int location_count;
    int grid[MAP_SIZE][MAP_SIZE];   /* index lokacie alebo NO_ROAD, grid[y][x] */
    int current;           /* kde tim je */
    int previous;          /* odkial prisiel */
    Team team;
    Vehicle vehicle;
    int steps;             /* pocet krokov */
    int rescued;           /* zachraneni ludia */
    int total_survivors;   /* vsetci prezivsi na mape na zaciatku */
    int events;            /* pocet nahodnych udalosti */
    int crises;            /* zvladnute krizove situacie */
    int event_pause;       /* kolko presunov este bez udalosti */
    unsigned int seed;
    GameResult result;
} GameState;

#endif

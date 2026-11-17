/*
 * Subor:     rescue.h
 * Ucel:      vsetky konstanty, enumy a struktury hry
 * Vlastnik:  Michal + Krystof
 * Tyzden:    2
 */
#ifndef RESCUE_H
#define RESCUE_H

/* ---------- Mapa ---------- */
#define MAP_SIZE               5    /* mriezka 5 x 5 */
#define MIN_LOCATIONS          6
#define MAX_LOCATIONS          10
#define BASE_INDEX             0    /* zakladna je vzdy lokacia 0 */
#define NUM_DIRECTIONS         4
#define NO_LOCATION            (-1) /* cesta neexistuje / prazdne policko */
#define NAME_LEN               24
#define LOOP_ROAD_CHANCE       35   /* % sanca na cestu medzi susedmi (slucky) */
#define STATE_SAFE_CHANCE      40   /* % bezpecna */
#define STATE_DAMAGED_CHANCE   35   /* % poskodena, zvysok je nebezpecna */
#define NUM_TERRAINS           5    /* cesta, dedina, les, rieka, hory (bez zakladne) */
#define NUM_HAZARDS            3    /* poskodena cesta, poziar, zosuv */

/* ---------- Prezivsi ---------- */
#define SURVIVOR_CHANCE        65   /* % lokacii s prezivsimi */
#define SURVIVORS_MIN          1
#define SURVIVORS_MAX          4
#define MIN_SURVIVOR_LOCATIONS 2
#define MEDKIT_PER_INJURED     2

/* ---------- Zaciatocny stav ---------- */
#define START_FUEL             100
#define START_WATER            20
#define START_FOOD             10
#define START_MEDKIT           15
#define START_REPAIR_KIT       10
#define START_CONDITION        100
#define START_STRENGTH         100
#define MAX_PERCENT            100

/* ---------- Pohyb: palivo a opotrebenie podla terenu ---------- */
#define FUEL_ROAD              5    /* aj zakladna */
#define FUEL_VILLAGE           6
#define FUEL_FOREST            8
#define FUEL_RIVER             9
#define FUEL_MOUNTAIN          12
#define WEAR_ROAD              1
#define WEAR_VILLAGE           1
#define WEAR_FOREST            2
#define WEAR_RIVER             3
#define WEAR_MOUNTAIN          4
#define FUEL_DAMAGED_EXTRA     2
#define WEAR_DAMAGED_EXTRA     1
#define FUEL_DANGEROUS_EXTRA   4
#define WEAR_DANGEROUS_EXTRA   2
#define WEAR_RANDOM_MAX        1    /* nahodne opotrebenie 0 az 1 % */

/* ---------- Nebezpecenstvo na mieste ---------- */
#define HAZARD_FIRE_STRENGTH   5    /* poziar: -5 % sil pri prichode */
#define HAZARD_ROAD_WEAR       1    /* poskodena cesta: +1 % opotrebenia */
#define HAZARD_LANDSLIDE_FUEL  2    /* zosuv: +2 paliva */

/* ---------- Chodza pesky ---------- */
#define WALK_STRENGTH_COST     10
#define WALK_STEPS             2

/* ---------- Kroky, voda, jedlo, sily ---------- */
#define WATER_PER_STEP         1
#define FOOD_EVERY_STEPS       2    /* jedlo -1 za kazdy druhy krok */
#define FOOD_PER_MEAL          1
#define LOW_SUPPLY_LIMIT       5    /* upozornenie pri 5 a menej */
#define HUNGER_STRENGTH_LOSS   20   /* bez vody alebo jedla -20 % sil za krok */
#define MAX_STEPS              200

/* ---------- Oprava ---------- */
#define REPAIR_COST            3
#define REPAIR_AMOUNT          20
#define REPAIR_BROKEN_CHANCE   75

/* ---------- Nahodne udalosti ---------- */
#define EVENT_CHANCE           30
#define EVENT_COOLDOWN         2    /* pocet presunov bez udalosti po udalosti */
#define WEIGHT_LANDSLIDE       40
#define WEIGHT_EARTHQUAKE      25
#define WEIGHT_ENGINE          35

/* ---------- Zosuv pody ---------- */
#define DETOUR_FUEL            6
#define DETOUR_WEAR            4
#define DETOUR_CHANCE          70
#define DETOUR_FAIL_WEAR       8
#define CLEAR_STEPS            2
#define CLEAR_STRENGTH         10
#define CLEAR_CHANCE           60
#define RETREAT_FUEL           4

/* ---------- Zemetrasenie a porucha motora ---------- */
#define QUAKE_WEAR_MIN         8
#define QUAKE_WEAR_MAX         20
#define QUAKE_WORSEN_CHANCE    60
#define ENGINE_DAMAGE_MIN      5
#define ENGINE_DAMAGE_MAX      15
#define ENGINE_MIN_CONDITION   1    /* porucha vozidlo nezniciuje */

/* ---------- Vstup ---------- */
#define INPUT_BUFFER_SIZE      64
#define SEED_MAX               1000000

/* ---------- Enumy ---------- */
typedef enum { DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST } Direction;

typedef enum {
    TERRAIN_BASE, TERRAIN_ROAD, TERRAIN_VILLAGE,
    TERRAIN_FOREST, TERRAIN_RIVER, TERRAIN_MOUNTAIN
} Terrain;

typedef enum { STATE_SAFE, STATE_DAMAGED, STATE_DANGEROUS } LocationState;

typedef enum {
    HAZARD_NONE, HAZARD_DAMAGED_ROAD, HAZARD_FIRE, HAZARD_LANDSLIDE
} Hazard;

typedef enum {
    EVENT_NONE, EVENT_LANDSLIDE, EVENT_EARTHQUAKE, EVENT_ENGINE
} EventType;

typedef enum {
    MOVE_NO_ROAD,   /* tym smerom cesta nevedie */
    MOVE_BLOCKED,   /* cesta je zablokovana */
    MOVE_TOO_WEAK,  /* vozidlo nepojazdne a tim nevladze ist pesky */
    MOVE_DROVE,     /* presun vozidlom */
    MOVE_WALKED     /* presun pesky */
} MoveResult;

typedef enum {
    REPAIR_OK, REPAIR_FAILED, REPAIR_NO_KIT, REPAIR_NOT_NEEDED
} RepairResult;

typedef enum {
    LANDSLIDE_DETOUR = 1, LANDSLIDE_CLEAR = 2, LANDSLIDE_RETREAT = 3
} LandslideChoice;

typedef enum {
    ENGINE_REPAIR = 1, ENGINE_WALK = 2, ENGINE_ABORT = 3
} EngineChoice;

typedef enum {
    RESULT_RUNNING,
    RESULT_SUCCESS,
    RESULT_ABORTED,
    RESULT_VEHICLE_DESTROYED,
    RESULT_EXHAUSTED,
    RESULT_NO_FUEL,
    RESULT_STUCK,
    RESULT_TIME_LIMIT
} GameResult;

/* ---------- Struktury ---------- */
typedef struct {
    char name[NAME_LEN];
    Terrain terrain;
    LocationState state;
    Hazard hazard;
    int x, y;                        /* poloha v mriezke */
    int neighbors[NUM_DIRECTIONS];   /* index susednej lokacie alebo NO_LOCATION */
    int blocked[NUM_DIRECTIONS];     /* 1 = cesta je zablokovana */
    int survivors;                   /* vsetci ludia na mieste (zdravi + zraneni) */
    int injured;                     /* z toho zraneni */
} Location;

typedef struct {
    int water;
    int food;
    int medkit;
    int repair_kit;
    int strength;                    /* sily timu 0 - 100 % */
} Team;

typedef struct {
    int fuel;
    int condition;                   /* technicky stav 0 - 100 % */
    int broken;                      /* 1 = porucha motora */
} Vehicle;

typedef struct {
    int steps;                       /* pocet krokov */
    int events;                      /* pocet nahodnych udalosti */
    int crises;                      /* pocet zvladnutych krizovych situacii */
    int rescued;                     /* zachraneni ludia */
    int total_survivors;             /* vsetci prezivsi na mape na zaciatku */
} Stats;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int location_count;
    int grid[MAP_SIZE][MAP_SIZE];    /* index lokacie alebo NO_LOCATION, grid[y][x] */
    int current;                     /* kde tim prave je */
    int previous;                    /* odkial tim prisiel */
    Team team;
    Vehicle vehicle;
    Stats stats;
    int event_cooldown;              /* kolko presunov este bez udalosti */
    unsigned int seed;
    GameResult result;
} GameState;

#endif

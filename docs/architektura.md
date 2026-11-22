# Architektúra – Záchranná výprava po katastrofe

> Verzia 2 (22. 11. 2026), po zjednodušení (R30). Podklady: `docs/zadanie.md` (má prednosť), `docs/plan-projektu.md`, `docs/rozhodnutia.md`.

## 1. Princípy

1. **Celý stav hry je v jednej štruktúre `GameState`.** Je to lokálna premenná v `main()` a funkcie dostávajú ukazovateľ `GameState *gs`. Žiadne globálne premenné.
2. **Každé číslo z pravidiel je konštanta v `rescue.h`.** Hra sa vyvažuje iba tam.
3. **Všetka náhoda ide cez `rand_range()` a `chance()`.** Rovnaký seed a vstup dajú rovnakú hru.
4. **Vstup iba cez `get_user_choice()`.** Nespadne a nezacyklí sa (R8).
5. **Každá slučka má pevnú hornú hranicu.** Platí to aj v kostre s prázdnymi stubmi.
6. **Vlastníctvo je po funkciách.** Každá funkcia, ktorú píše tím, má značku `@TASK meno`.

## 2. Súbory a kto čo robí

| Súbor | Obsah | Michal | Kryštof | Ondrej | Matej |
|---|---|---|---|---|---|
| `rescue.h` | konštanty, `enum`, `struct` | ✔ (2) | ✔ (2) | | |
| `main.c` | `main`, seed, začiatok hry, herná slučka, mazanie obrazovky | ✔ (3 – 4) | | | |
| `utils.c` | `get_user_choice`, `init_random`, `rand_range`, `chance`, `clamp` | | | ✔ (2) | |
| `map.c` | `init_map`, `map_is_connected`, `set_blocked`, `move_team` | ✔ (3 – 4) | | | |
| `display.c` | `print_status`, `print_location` · `menu_main` · `print_summary` | | ✔ (3) | ✔ (3, 5) | |
| `team.c` | `fuel_cost`, `wear_cost`, `vehicle_can_drive` · `advance_turn`, `print_warnings` · `repair_vehicle` · `check_game_over` | ✔ (5) | ✔ (4) | ✔ (4) | ✔ (4) |
| `survivors.c` | `handle_survivors` | | ✔ (5) | | |
| `events.c` | `run_random_event`, `earthquake` · `landslide` · `engine_failure` | ✔ (6) | ✔ (6) | ✔ (6) | |
| `tests/` | `test.h` (rámec), 5 testovacích programov | | | | ✔ (2 – 7) |
| `tools/` | `make_skeleton.py` (kostra), `bot.py` (vyváženie) | ✔ (7) | | | |

Čísla v zátvorke sú týždne podľa plánu. Presný zoznam úloh je v `docs/ulohy/prehlad.md`.

## 3. Závislosti

```
main.c ──> display, map, team, survivors, events, utils
events ──> map (set_blocked, map_is_connected), team (vehicle_can_drive, advance_turn, repair_vehicle)
map ─────> team (fuel_cost, wear_cost, vehicle_can_drive, advance_turn)
survivors > team (advance_turn)
všetko ──> utils, rescue.h
```

Závislosti idú iba „nadol“. Žiadny modul nevolá `main.c`.

## 4. Dátové štruktúry (`rescue.h`)

```c
typedef enum { NORTH, SOUTH, EAST, WEST } Direction;
typedef enum { TERRAIN_BASE, TERRAIN_ROAD, TERRAIN_VILLAGE, TERRAIN_FOREST,
               TERRAIN_RIVER, TERRAIN_MOUNTAIN } Terrain;
typedef enum { SAFE, DAMAGED, DANGEROUS } LocationState;
typedef enum { HAZARD_NONE, HAZARD_BROKEN_ROAD, HAZARD_FIRE, HAZARD_LANDSLIDE } Hazard;
typedef enum { RUNNING, SUCCESS, ABORTED, EXHAUSTED, STUCK, TIME_LIMIT } GameResult;

typedef struct {                 /* jedno miesto na mape */
    char name[NAME_LEN];
    Terrain terrain;  LocationState state;  Hazard hazard;
    int x, y;                    /* poloha v mriezke 5x5 */
    int neighbors[4];            /* index suseda na S, J, V, Z alebo NO_ROAD (-1) */
    int blocked[4];              /* 1 = cesta zablokovana */
    int survivors, injured;      /* ludia na mieste, z toho zraneni */
} Location;

typedef struct { int water, food, medkit, repair_kit, strength; } Team;
typedef struct { int fuel, condition, broken; } Vehicle;

typedef struct {
    Location locations[MAX_LOCATIONS];  int location_count;
    int grid[MAP_SIZE][MAP_SIZE];       /* index miesta alebo NO_ROAD, grid[y][x] */
    int current, previous;              /* kde tim je a odkial prisiel */
    Team team;  Vehicle vehicle;
    int steps, rescued, total_survivors, events, crises;
    int event_pause;                    /* presuny bez udalosti (R10) */
    unsigned int seed;
    GameResult result;
} GameState;
```

## 5. Priebeh hry

```
main:   seed -> init_random -> init_game (zasoby + init_map) -> clear_screen
        kym result == RUNNING:  play_turn, result = check_game_over
        print_summary

play_turn:
        print_status, print_location, print_warnings
        volba = menu_main()                     1-4 smer, 5 oprava, 6 prerusit
        clear_screen()                          nova obrazovka (R29)
        1-4: ak move_team(smer):                vozidlom, inak pesky (R6)
                 ak nie sme na zakladni: run_random_event   (moze vratit spat)
                 handle_survivors              (ak su na mieste ludia)
        5:   repair_vehicle
        6:   result = ABORTED
```

**Presun (`move_team`):** neexistujúca alebo zablokovaná cesta → nič sa nezmení (scenár 3). Inak vozidlom (palivo, opotrebenie, 1 krok), ak `vehicle_can_drive`. Inak pešo (−10 % síl, 2 kroky), ak sily > 10 %. Na mieste s požiarom −5 % síl.

**Udalosti (`run_random_event`):** pauza po udalosti (R10) → `chance(30)` → váhy 40 / 25 / 35. Porucha motora iba pri funkčnom motore.

**Koniec hry (`check_game_over`)**, poradie je dôležité:
1. na základni a ≥ 1 zachránený → `SUCCESS`,
2. hráč prerušil → `ABORTED`,
3. sily 0 → `EXHAUSTED`,
4. viac ako 200 krokov → `TIME_LIMIT`,
5. nedá sa ísť vozidlom ani pešo a nedá sa opraviť → `STUCK` (R19).

## 6. Testy

`tests/test.h` obsahuje `CHECK`, `TEST_SUMMARY`, pevnú testovaciu mapu (`setup_test_game`) a `set_input("1\n")`, ktoré pripraví odpoveď hráča pre funkcie s otázkou.

| Program | Testuje |
|---|---|
| `test_utils` | vstup (písmená, prázdny riadok, obrovské číslo, EOF), náhoda, seed, `clamp` |
| `test_map` | mapa pre seedy 1 – 1000, rovnaký seed, presun (scenáre 2, 3, 8) |
| `test_team` | palivo, opotrebenie, zásoby, oprava (scenár 7), koniec hry (12, 13) |
| `test_survivors` | pomoc a pokračovať (scenáre 4, 5), nedostatok materiálu |
| `test_events` | pauza, zemetrasenie (6, 10), zosuv, porucha motora (6) |

Scenáre 1, 9 (celá hra), 11, 12, 13 sa navyše overujú ručne so seedom a vstupom z `tests/inputs/` (`docs/testy.md`).

## 7. Kostra

`tools/make_skeleton.py` skopíruje projekt do `skeleton/` a telá funkcií `@TASK` nahradí stubmi, ktoré sa preložia (`return 0;`, `return "?";` alebo nič, `(void)parameter;`). Kostra sa preloží s `-Werror`, hra sa spustí a skončí. Voľba `--keep-weeks N` nechá hotové úlohy zo súborov s týždňom ≤ N.

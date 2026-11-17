# Architektúra – Záchranná výprava po katastrofe

> Stav: **návrh na schválenie** (2026-11-17). Kým ho Michal neschváli, nepíše sa kód.
> Podklady: `docs/zadanie.md` (má prednosť), `docs/prompt-claude-code.md`, `docs/plan-projektu.md`, `docs/rozhodnutia.md` (R1 – R7).

## 1. Hlavné princípy

1. **Jeden súbor = jeden vlastník.** Nikto neupravuje cudzí súbor, takže v Gite nevznikajú konflikty.
2. **Logika je oddelená od vstupu a výstupu.** Funkcie, ktoré počítajú alebo menia stav (`fuel_cost`, `rescue_survivors`, `check_game_over` …), nič nevypisujú ani nečítajú. Dajú sa teda testovať bez hrania. Dialógy s hráčom sú tenké funkcie `ask_…` / `handle_…`, ktoré iba volajú logiku.
3. **Celý stav hry je v jednej štruktúre `GameState`.** Odovzdáva sa ako `GameState *gs` a nie sú žiadne globálne premenné.
4. **Každé číslo z pravidiel je konštanta v `rescue.h`.** Hra sa vyvažuje iba tam.
5. **Všetka náhoda ide cez `rand_range()` a `chance()`.** Rovnaký seed a rovnaký vstup dajú rovnakú hru.
6. **Každá slučka má pevnú hornú hranicu.** Žiadne „skúšaj, kým sa nepodarí“, takže nekonečná slučka nevznikne ani pri zlom vstupe alebo prázdnych stuboch v kostre.

## 2. Súbory, vlastníci a týždne

| Súbor | Obsah | Vlastník | Týž. |
|---|---|---|---|
| `src/rescue.h` | konštanty, `enum`, `struct` | Michal + Kryštof | 2 |
| `src/utils.c/.h` | `get_user_choice`, `init_random`, `rand_range`, `chance`, `clamp` | Ondrej | 2 |
| `src/map.c/.h` | `init_map`, prepojenie a blokovanie ciest, súvislosť | Michal | 3 |
| `src/display.c/.h` | názvy enumov, `print_status`, `print_location` | Kryštof | 3 |
| `src/menu.c/.h` | hlavné menu, menu zablokovanej cesty | Ondrej | 3 |
| `src/movement.c/.h` | `init_game`, `game_move`, chôdza pešo, efekt nebezpečenstva | Michal | 3 – 4 |
| `src/vehicle.c/.h` | `fuel_cost`, `wear_cost`, `vehicle_can_drive` | Ondrej | 4 |
| `src/supplies.c/.h` | `game_advance_turn`, nízke zásoby, upozornenia | Kryštof | 4 |
| `src/repair.c/.h` | `repair_vehicle` | Matej | 4 |
| `src/survivors.c/.h` | `rescue_survivors`, `ask_help_survivors` | Kryštof | 5 |
| `src/endgame.c/.h` | `check_game_over`, `team_can_continue` | Michal | 5 |
| `src/summary.c/.h` | `result_text`, `print_summary` | Ondrej | 5 |
| `src/events.c/.h` | `event_should_happen`, `pick_event`, `event_earthquake`, `run_random_event` | Michal | 6 |
| `src/event_landslide.c/.h` | `landslide_detour`, `clear_obstacle`, `landslide_retreat`, `handle_landslide` | Ondrej | 6 |
| `src/event_engine.c/.h` | `engine_failure_start`, `handle_engine_failure` | Kryštof | 6 |
| `src/main.c` | `main`, výber seedu, herná slučka, dialógy presunu | Michal | 3 – 4 |
| `tests/` | rámec, unit testy, 13 scenárov | Matej | 2 – 7 |
| `tools/make_skeleton.py` | generovanie kostry | Michal | 7 |

Zmeny oproti promptu (R5): súbor `game.c` je rozdelený na `main.c` (slučka a dialógy) a `movement.c` (testovateľná logika presunu). Odložené sú `merge_single.py`, bot, CI a `build.bat` (R1).

## 3. Závislosti modulov

```mermaid
graph TD
    main[main.c] --> menu & display & movement & survivors & events & repair & endgame & summary & supplies
    events --> event_landslide & event_engine & map
    event_engine --> repair
    event_landslide --> movement
    movement --> vehicle & supplies & map
    endgame --> vehicle & map
    survivors & repair & supplies & vehicle & map & menu & summary & display --> utils
    utils --> rescue[rescue.h]
```

Pravidlo: závislosti idú iba „nadol“, k `utils` a `rescue.h`. Modul nižšie nikdy nevolá modul vyššie. Každý `.c` zahŕňa `rescue.h` a hlavičky modulov, ktoré volá.

## 4. Dátové štruktúry (`rescue.h`)

```c
typedef enum { DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST } Direction;          /* NUM_DIRECTIONS = 4 */
typedef enum { TERRAIN_BASE, TERRAIN_ROAD, TERRAIN_VILLAGE,
               TERRAIN_FOREST, TERRAIN_RIVER, TERRAIN_MOUNTAIN } Terrain;
typedef enum { STATE_SAFE, STATE_DAMAGED, STATE_DANGEROUS } LocationState;
typedef enum { HAZARD_NONE, HAZARD_DAMAGED_ROAD, HAZARD_FIRE, HAZARD_LANDSLIDE } Hazard;
typedef enum { EVENT_NONE, EVENT_LANDSLIDE, EVENT_EARTHQUAKE, EVENT_ENGINE } EventType;
typedef enum { MOVE_NO_ROAD, MOVE_BLOCKED, MOVE_TOO_WEAK, MOVE_DROVE, MOVE_WALKED } MoveResult;
typedef enum { REPAIR_OK, REPAIR_FAILED, REPAIR_NO_KIT, REPAIR_NOT_NEEDED } RepairResult;
typedef enum { RESULT_RUNNING, RESULT_SUCCESS, RESULT_ABORTED, RESULT_VEHICLE_DESTROYED,
               RESULT_EXHAUSTED, RESULT_NO_FUEL, RESULT_STUCK, RESULT_TIME_LIMIT } GameResult;

typedef struct {
    char name[NAME_LEN];
    Terrain terrain;
    LocationState state;
    Hazard hazard;
    int x, y;                        /* poloha v mriezke 5x5 */
    int neighbors[NUM_DIRECTIONS];   /* index susednej lokacie alebo -1 */
    int blocked[NUM_DIRECTIONS];     /* 1 = cesta zablokovana */
    int survivors;                   /* vsetci ludia na mieste (zdravi + zraneni) */
    int injured;                     /* z toho zraneni */
} Location;

typedef struct { int water, food, medkit, repair_kit, strength; } Team;
typedef struct { int fuel, condition, broken; } Vehicle;   /* condition 0-100, broken = porucha motora */
typedef struct { int steps, events, crises, rescued, total_survivors; } Stats;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int location_count;
    int grid[MAP_SIZE][MAP_SIZE];    /* index lokacie alebo -1 */
    int current, previous;           /* kde tim je a odkial prisiel */
    Team team;
    Vehicle vehicle;
    Stats stats;
    int event_cooldown;              /* kolko presunov este bez udalosti */
    unsigned int seed;
    GameResult result;
} GameState;
```

Spotrebované zdroje sa v súhrne počítajú ako `START_… − aktuálna hodnota`, lebo vo verzii 1 sa nič nedopĺňa. Ak pribudne doplňovanie na základni (rozšírenie), do `Stats` sa doplnia počítadlá.

## 5. Konštanty (výber, celý zoznam bude v `rescue.h`)

| Oblasť | Konštanty |
|---|---|
| Mapa | `MAP_SIZE 5`, `MIN_LOCATIONS 6`, `MAX_LOCATIONS 10`, `BASE_INDEX 0`, `LOOP_ROAD_CHANCE 35`, `STATE_SAFE_CHANCE 40`, `STATE_DAMAGED_CHANCE 35`, `SURVIVOR_CHANCE 65`, `SURVIVORS_MIN 1`, `SURVIVORS_MAX 4`, `MIN_SURVIVOR_LOCATIONS 2` |
| Štart | `START_FUEL 100`, `START_WATER 20`, `START_FOOD 10`, `START_MEDKIT 15`, `START_REPAIR_KIT 10`, `START_CONDITION 100`, `START_STRENGTH 100` |
| Presun | `FUEL_ROAD 5`, `FUEL_VILLAGE 6`, `FUEL_FOREST 8`, `FUEL_RIVER 9`, `FUEL_MOUNTAIN 12`, `WEAR_…` 1/1/2/3/4, `FUEL_DAMAGED_EXTRA 2`, `WEAR_DAMAGED_EXTRA 1`, `FUEL_DANGEROUS_EXTRA 4`, `WEAR_DANGEROUS_EXTRA 2`, `WEAR_RANDOM_MAX 1` |
| Nebezpečenstvo | `HAZARD_FIRE_STRENGTH 5`, `HAZARD_ROAD_WEAR 1`, `HAZARD_LANDSLIDE_FUEL 2` |
| Pešo | `WALK_STRENGTH_COST 10`, `WALK_STEPS 2` |
| Zásoby | `WATER_PER_STEP 1`, `FOOD_EVERY_STEPS 2`, `LOW_SUPPLY_LIMIT 5`, `HUNGER_STRENGTH_LOSS 20`, `MEDKIT_PER_INJURED 2`, `MAX_STEPS 200` |
| Oprava | `REPAIR_COST 3`, `REPAIR_AMOUNT 20`, `REPAIR_BROKEN_CHANCE 75` |
| Udalosti | `EVENT_CHANCE 30`, `EVENT_COOLDOWN 2`, `WEIGHT_LANDSLIDE 40`, `WEIGHT_EARTHQUAKE 25`, `WEIGHT_ENGINE 35` |
| Zosuv | `DETOUR_FUEL 6`, `DETOUR_WEAR 4`, `DETOUR_CHANCE 70`, `DETOUR_FAIL_WEAR 8`, `CLEAR_STEPS 2`, `CLEAR_STRENGTH 10`, `CLEAR_CHANCE 60`, `RETREAT_FUEL 4` |
| Zemetrasenie, motor | `QUAKE_WEAR_MIN 8`, `QUAKE_WEAR_MAX 20`, `QUAKE_WORSEN_CHANCE 60`, `ENGINE_DAMAGE_MIN 5`, `ENGINE_DAMAGE_MAX 15` |

## 6. Priebeh hry

### Štart (`main`)
1. Seed sa berie z argumentu, inak ho program vypýta. `0` znamená `time(NULL)`. Seed sa vypíše.
2. `init_random(seed)` → `init_game(gs, seed)` (zásoby, vozidlo, `init_map`).
3. `run_game(gs)` → `print_summary(gs)`.

### Jeden ťah (`run_game`)

```
kym gs->result == RESULT_RUNNING:
    print_status, print_location (aj smery, zablokovane oznacene), print_supply_warnings
    volba = menu_main()                       1-4 smer, 5 oprava, 6 prerusit
    1-4 -> handle_move(gs, smer)
    5   -> repair_vehicle(gs) + vypis vysledku
    6   -> gs->result = RESULT_ABORTED
    ak bezi: gs->result = check_game_over(gs)
```

### Presun (`handle_move` v `main.c`, logika v `movement.c`)

```
r = game_move(gs, smer)
  MOVE_NO_ROAD  -> "Tym smerom cesta nevedie."   (nic sa nespotrebuje, nie je to krok)
  MOVE_BLOCKED  -> menu: 1 odstranit prekazku (clear_obstacle), 2 spat do menu
  MOVE_TOO_WEAK -> "Vozidlo je nepojazdne a tim nema sily ist pesky."
  MOVE_DROVE    -> palivo -= fuel_cost, stav -= wear_cost, 1 krok
  MOVE_WALKED   -> sily -= 10, 2 kroky (vozidlo pokazene alebo malo paliva)
po uspesnom presune:
  efekt nebezpecenstva ciela (R7)
  ak ciel nie je zakladna: run_random_event(gs)   (moze vratit tim na predosle miesto)
  ak tim zostal v cieli a su tam prezivsi: ask_help_survivors -> rescue_survivors (1 krok)
```

`game_move` vypočíta cenu ešte pred presunom. Ak sa presun nedá spraviť, stav sa nezmení (scenár 3).

### Krok (`game_advance_turn(gs, n)`)
Pre každý z `n` krokov: `steps++`, voda −1, každý druhý krok jedlo −1 (nikdy pod 0). Ak je potom voda alebo jedlo na 0, sily −20 % (najmenej 0). Krokom je presun, záchrana, oprava (aj neúspešná, lebo materiál sa minul), odstránenie prekážky (2 kroky) a obchádzka alebo návrat pri zosuve.

### Udalosti (`events.c`)
- `event_should_happen`: ak `event_cooldown > 0`, iba ho zníži. Inak `chance(30)`. Po udalosti je `event_cooldown = 2`.
- `pick_event`: váhy 40 / 25 / 35. Ak je vozidlo pokazené, porucha motora sa z výberu vynechá (súčet váh je 65).
- **Zosuv:** 1 obísť (iba ak vozidlo môže ísť a má 6 paliva), 2 odstrániť (`clear_obstacle`, tá istá funkcia ako pri zablokovanej ceste), 3 vrátiť sa (4 paliva, inak pešo). Pri neúspechu alebo návrate je `current = previous`.
- **Zemetrasenie:** vozidlo −8 až −20 %. Zablokuje sa náhodná cesta z dostupných nezablokovaných (v oboch smeroch). S pravdepodobnosťou 60 % sa jedna náhodná lokácia (nie základňa) zhorší o stupeň. Z bezpečnej na poškodenú dostane aj nebezpečenstvo.
- **Porucha motora:** stav −5 až −15 % (najmenej 1), `broken = 1`. Potom 1 oprava (`repair_vehicle`, 75 %), 2 ďalej pešo, 3 prerušiť.
- **Krízová situácia je zvládnutá**, keď sa podarí obchádzka, odstránenie prekážky alebo oprava po poruche. Do súhrnu sa zapisuje ako `stats.crises`.

### Koniec hry (`check_game_over`, poradie je dôležité)
1. Tím je na základni a `rescued ≥ 1` → **úspech** (prednosť pred všetkým).
2. Výprava je prerušená → `RESULT_ABORTED`.
3. Stav vozidla 0 → zničené vozidlo.
4. Sily 0 → vyčerpaný tím.
5. Viac ako 200 krokov → časový limit.
6. `team_can_continue` je nepravda → `RESULT_NO_FUEL`, ak vozidlo funguje, ale palivo nestačí na žiadnu cestu. Inak `RESULT_STUCK`.

`team_can_continue`: existuje aspoň jedna cesta, ktorou sa dá ísť vozidlom alebo pešo (sily > 10)? Alebo zablokovaná cesta, ktorú tím vládze odstrániť (sily > 10)? Alebo pokazené vozidlo, ktoré sa dá opraviť (materiál ≥ 3) a potom sa dá niekam ísť?

## 7. Vstup

- `get_user_choice(min, max)`: `fgets` do buffra, `strtol`. Kontroluje sa, či za číslom nie je iný text a či je číslo v rozsahu. Pri chybe vypíše „Neplatna volba, zadaj cislo X-Y.“ a pýta sa znova.
- **EOF (koniec vstupu) vráti `max`.** Posledná možnosť každého menu je preto vždy bezpečná a vždy dostupná: „prerušiť výpravu“, „pokračovať ďalej“, „vrátiť sa“, „späť do menu“. Hra sa tak pri skončenom vstupe vždy ukončí a nezacyklí sa.
- Ak `main.c` dostane voľbu mimo menu (to sa môže stať iba s prázdnymi stubmi v kostre), výpravu preruší. Kostra sa tak vždy spustí aj ukončí.

## 8. Generovanie mapy (`init_map`)

1. Vyprázdni sa mriežka (`-1`). Základňa (index 0) ide doprostred: (2, 2), terén základňa, bezpečná, bez preživších.
2. Náhodný počet lokácií 6 až 10. Pre každú novú lokáciu sa vytvorí **zoznam všetkých kandidátov** (existujúca lokácia, smer na voľné políčko) a vyberie sa náhodný kandidát. Nová lokácia sa naň umiestni a prepojí obojsmerne. Nie je tu slučka typu „skúšaj, kým sa trafíš“.
3. Slučky: pre každú dvojicu susedných, ešte neprepojených lokácií (iba východ a juh, aby sa nič nerátalo dvakrát) sa pridá cesta s pravdepodobnosťou 35 %.
4. Vlastnosti: názov z tabuľky bez opakovania, terén (5 druhov, rovnaká šanca), stav 40/35/25, nebezpečenstvo iba pri poškodenej alebo nebezpečnej lokácii.
5. Preživší s pravdepodobnosťou 65 %: 1 až 4 ľudia, zranených 0 až všetci. Ak ich je menej ako na 2 miestach, prejdú sa lokácie po poradí od náhodného miesta a doplnia sa.
6. `map_is_connected` (prehľadávanie do šírky s poľom ako frontom) slúži testom.

## 9. Testy

- `tests/test_framework.h`: `CHECK(podmienka, "popis")` vypíše `OK` alebo `FAIL`, `TEST_SUMMARY()` vráti 1 pri chybe.
- Každý modul má vlastný testovací program (`test_utils`, `test_map`, `test_vehicle`, `test_supplies`, `test_repair`, `test_survivors`, `test_endgame`, `test_events`, `test_movement`). Linkujú sa so všetkými modulmi okrem `main.c`.
- `test_utils` číta vstup z pripravených súborov (`freopen` na `stdin`): písmená, prázdne riadky, obrovské čísla, číslo s textom, EOF.
- `test_map` overuje mapu pre seedy 1 až 1000.
- `test_scenarios.c`, **13 scenárov zo zadania:**
  - Scenáre 2 až 8 a 10 sa testujú priamo cez funkcie, s pripraveným `GameState` (napríklad scenár 8: palivo 0 → `game_move` vráti `MOVE_WALKED`).
  - Scenáre 1, 9, 11, 12 a 13 sa testujú spustením skutočnej hry: `system("rescue 42 < tests/inputs/scenar_12.txt > tests/out/scenar_12.txt")` a hľadaním očakávaného textu vo výstupe. Scenár 9 porovná dva výstupy s rovnakým seedom.
- Michalove funkcie majú testy tiež, aby referencia bola overená celá.

## 10. Kostra (`tools/make_skeleton.py`)

Funkcie, ktoré nerobí Michal, sú označené takto:

```c
/* @TASK ondrej fuel_cost: vypocet spotreby paliva podla terenu a stavu */
int fuel_cost(const Location *loc)
{
    /* @BEGIN */
    ...
    /* @END */
}
```

Skript skopíruje projekt (bez `.git`, `docs/ulohy` zostanú) do `skeleton/` a telo medzi značkami nahradí stubom podľa návratového typu: `void` → nič, ukazovateľ → `return "?";` (iba `const char *`), ostatné → `return 0;`. Pre každý parameter pridá `(void)meno;`, aby `-Wextra` nehlásil nepoužité parametre, a doplní komentár `TODO (meno): popis`. Skript overí, že kostra sa preloží a že `./rescue 1 < /dev/null` skončí.

## 11. Build

`Makefile`: `make` (hra `rescue`), `make test`, `make skeleton`, `make clean`. Prepínače `-std=c99 -Wall -Wextra -pedantic`. Návod na Visual Studio bude v README.

## 12. Otvorené otázky na schválenie

1. **Dialógy situácií sú v module, ktorý ich rieši:** `ask_help_survivors` je v `survivors.c` (Kryštof), `handle_landslide` v `event_landslide.c` (Ondrej), `handle_engine_failure` v `event_engine.c` (Kryštof). V `menu.c` (Ondrej) je iba hlavné menu a menu zablokovanej cesty. Ondrej má podľa plánu v týždni 3 „menu a jednoduchú hernú slučku“, ale slučka je v `main.c` (Michal). Ondrejovi zostane menu.
2. **Kostra a týždeň 2:** dnes je týždeň 3. Ak tím už má `rescue.h`, `utils` a testovací rámec, kostra ich jednoducho nahradí vašimi verziami (rozhrania musia sedieť s referenciou). Chceš, aby skript vedel nechať vybrané osoby alebo týždne hotové (napr. `--done-weeks 2`)?

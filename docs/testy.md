# Testy

Spustenie z koreňa projektu: `make test`. Každý testovací program vypíše `OK` alebo `FAIL` pri každej kontrole a na konci súčet. Ak niečo zlyhá, `make test` skončí chybou.

Testy sa spúšťajú z koreňa projektu, lebo čítajú `tests/inputs/` a spúšťajú `./rescue`.

## 13 scenárov zo zadania (`tests/test_scenarios.c`)

| ID | Scenár zo zadania | Postup testu | Očakávaný výsledok | Funkcia testu | Stav |
|---|---|---|---|---|---|
| 1 | Spustenie programu | `./rescue 42` so vstupom `scenar_01.txt` (`6`) | výstup obsahuje seed, štartové zásoby a dostupné smery | `scenario_01` | OK |
| 2 | Hráč zvolí dostupný smer | testovacia mapa, `game_move(sever)` | `MOVE_DROVE`, tím je v lese, palivo kleslo | `scenario_02` | OK |
| 3 | Cesta, ktorá neexistuje | testovacia mapa, `game_move(juh)` | `MOVE_NO_ROAD`, celý stav hry je bajt po bajte rovnaký | `scenario_03` | OK |
| 4 | Pomoc preživším | tím v lese (3 ľudia, 1 zranený), dialóg so vstupom `1` | zachránení +3, zdravotnícky materiál −2 | `scenario_04` | OK |
| 5 | Preživší, ale pokračovať | to isté, vstup `2` | zachránení 0, ľudia zostali, materiál sa nezmenil | `scenario_05` | OK |
| 6 | Udalosť poškodí vozidlo | `quake_damage_vehicle`, `engine_failure_start` | stav vozidla klesol, pri poruche motor nejde | `scenario_06` | OK |
| 7 | Oprava poškodeného vozidla | stav 60 %, `repair_vehicle` | stav 80 %, opravárenský materiál −3 | `scenario_07` | OK |
| 8 | Palivo klesne na nulu | palivo 0, `game_move` | vozidlo nejde (`vehicle_can_drive` = 0), tím ide iba pešo | `scenario_08` | OK |
| 9 | Známy seed | 2× `./rescue 159` s rovnakým vstupom, 1× `./rescue 160` | dva výstupy so seedom 159 sú zhodné aj s udalosťami, seed 160 dá iný | `scenario_09` | OK |
| 10 | Ďalšie zemetrasenie | `handle_earthquake` na testovacej mape | jedna cesta zablokovaná v oboch smeroch, vozidlo poškodené | `scenario_10` | OK |
| 11 | Neplatný vstup | `./rescue 42`, vstup `abc`, prázdny riadok, `2x`, `999`, `-3`, `6` | „Neplatna volba, zadaj cislo 1-6.“, hra normálne skončí | `scenario_11` | OK |
| 12 | Záchrana a návrat | `./rescue 337`, vstup `1 1 2` | „Vysledok: USPECH“ a záverečné štatistiky | `scenario_12` | OK |
| 13 | Tím stratí možnosť pokračovať | `./rescue 176`, vstup `scenar_13.txt` | „Vysledok: NEUSPECH“, „Dovod: Tim uviazol …“ | `scenario_13` | OK |

## Konce hry: seed a vstup pre každý typ

Overuje ich `all_endings()` v `tests/test_scenarios.c`. Ručne: `./rescue SEED < tests/inputs/SUBOR.txt`.

| Koniec | Seed | Vstup (čísla po riadkoch) | Súbor |
|---|---|---|---|
| úspech | 337 | `1 1 2` | `koniec_uspech.txt` |
| prerušenie | 474 | `6` | `koniec_prerusenie.txt` |
| vyčerpaný tím | 232 | `3 1 3 4 2 4 4 3 2 1 3 4 1 3 4` | `koniec_vycerpanie.txt` |
| došlo palivo | 168 | `2 1 2 3 3 2 2 2 1 2 1 2 2 1 1 4 2 1 2 4` | `koniec_palivo.txt` |
| došlo palivo v nebezpečnej zóne | 159 | `3 4 2 2 2 1 4 4 1 5 4 3 1 2 1 2 1 1 3 2 1 4 2 1 4 2` | `koniec_palivo_zona.txt` |
| uviaznutie | 176 | `2 1 2 1 2 1 1 3 2 1 1 2 1 3 4 2 1 3 3 1 2 4 2 3 2 4 3` | `koniec_uviaznutie.txt` |
| zničené vozidlo | – | v hre sa nedá dosiahnuť (R11), test `test_endgame` | – |
| časový limit | – | v hre sa nedá dosiahnuť (R11), test `test_endgame` | – |

## Testy modulov

| Program | Čo testuje | Kontrol |
|---|---|---|
| `test_utils` | `parse_choice`, `get_user_choice` (písmená, prázdny riadok, obrovské číslo, číslo s textom, príliš dlhý riadok, EOF), `rand_range`, `chance`, rovnaký seed, `clamp` | 18 |
| `test_map` | pre seedy 1 – 1000: 6 – 10 lokácií, základňa, obojsmerné cesty, súvislosť, preživší aspoň na 2 miestach, unikátne názvy; rovnaký seed = rovnaká mapa; blokovanie ciest | 9 |
| `test_display` | prevody terénu, stavu, nebezpečenstva a smeru na text | 9 |
| `test_vehicle` | palivo a opotrebenie pre každý terén, stav a nebezpečenstvo; poškodenie; pojazdnosť | 18 |
| `test_supplies` | voda, jedlo každý druhý krok, strata síl, hranice 0, upozornenie pri 5 | 13 |
| `test_repair` | zbytočná oprava, +20 %, max 100 %, bez materiálu, pokazené vozidlo (úspech aj neúspech) | 12 |
| `test_survivors` | koľko zranených sa dá ošetriť, záchrana všetkých, čiastočná záchrana | 12 |
| `test_movement` | začiatočný stav, odmietnuté presuny bez zmeny, jazda, chôdza, požiar, návrat | 21 |
| `test_endgame` | úspech a jeho prednosť, každý dôvod neúspechu, uviaznutie, zablokované cesty | 16 |
| `test_events` | odpočet, váhy udalostí, porucha iba pri funkčnom vozidle, zemetrasenie, zosuv, porucha motora | 23 |
| `test_summary` | názov výsledku, percentá, osobitná hláška v nebezpečnej zóne | 8 |
| `test_scenarios` | 13 scenárov + 6 koncov hry | 21 |
| **spolu** | | **180** |

## Ďalšie kontroly (ručne, 17. 11. 2026)

- preklad bez varovaní: gcc 16 a clang 23 s `-std=c99 -Wall -Wextra -pedantic`,
- všetky testy a 400 náhodných hier s nezmyselným vstupom pod AddressSanitizer a UndefinedBehaviorSanitizer bez chyby,
- `./rescue < /dev/null` (vstup hneď skončí) aj `./rescue abc` (zlý seed) skončia normálne.

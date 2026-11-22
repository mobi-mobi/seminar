# Prehľad kariet úloh

Karty sú v súlade s `docs/plan-projektu.md`. Každá funkcia so značkou `@TASK meno tyzden funkcia` (spolu 25) je na niektorej karte. Odhad je **asi 1 hodina na človeka a týždeň**.

Michalove časti sú v kostre hotové (mapa, presun, herná slučka, koniec hry, výber udalostí, zemetrasenie). Michal ich má vedieť vysvetliť (`michal/obhajoba.md`) a kontroluje kód ostatných.

| Týždeň | Michal (hotové v kostre) | Kryštof | Ondrej | Matej |
|---|---|---|---|---|
| 2 (9. 11. – 15. 11.) | `rescue.h`, `Makefile` | [dátové štruktúry](krystof/tyzden-02-datove-struktury.md) | [vstup a náhoda](ondrej/tyzden-02-vstup-a-nahoda.md) | [testovací rámec](matej/tyzden-02-testovaci-ramec.md) |
| 3 (16. 11. – 22. 11.) | mapa (`init_map`), `main.c` | [výpis stavu a miesta](krystof/tyzden-03-vypis-stavu.md) | [hlavné menu](ondrej/tyzden-03-menu.md) | [testy mapy](matej/tyzden-03-testy-mapy.md) |
| 4 (23. 11. – 29. 11.) | presun (`move_team`) | [voda, jedlo, sily](krystof/tyzden-04-zasoby-a-sily.md) | [palivo a opotrebenie](ondrej/tyzden-04-palivo-a-opotrebenie.md) | [oprava vozidla](matej/tyzden-04-oprava-vozidla.md) |
| 5 (30. 11. – 6. 12.) | koniec hry (`check_game_over`) | [záchrana preživších](krystof/tyzden-05-prezivsi.md) | [záverečné hodnotenie](ondrej/tyzden-05-zaverecne-hodnotenie.md) | [testy konca hry](matej/tyzden-05-testy-konca-hry.md) |
| 6 (7. 12. – 13. 12.) | výber udalosti, zemetrasenie | [porucha motora](krystof/tyzden-06-porucha-motora.md) | [zosuv pôdy](ondrej/tyzden-06-zosuv-pody.md) | [testy udalostí](matej/tyzden-06-testy-udalosti.md) |
| 7 (14. 12. – 20. 12.) | preklad vo Visual Studiu, kontrola kódu | [vyváženie](krystof/tyzden-07-vyvazenie.md) | [vyváženie](ondrej/tyzden-07-vyvazenie.md) | [scenáre zo zadania](matej/tyzden-07-scenare-zo-zadania.md) |
| 8 (21. 12. – 27. 12.) | finálna kontrola, odovzdanie | návod na hranie v README | návod na preklad v README | finálny prehľad testov |

## Kde čo je

| Súbor | Kto v ňom píše |
|---|---|
| `src/utils.c` | Ondrej |
| `src/display.c` | Kryštof (`print_status`, `print_location`), Ondrej (`menu_main`, `print_summary`) |
| `src/team.c` | Ondrej (palivo), Kryštof (zásoby), Matej (oprava); `check_game_over` je Michalov |
| `src/survivors.c` | Kryštof |
| `src/events.c` | Ondrej (`landslide`), Kryštof (`engine_failure`); výber a zemetrasenie sú Michalove |
| `tests/` | Matej (funkcie `@TASK matej`), ostatné testy sú hotové |

V jednom súbore píše viac ľudí, ale každý iba svoje funkcie. Konflikt v Gite vznikne, iba keď dvaja upravia tú istú funkciu.

## Ako pracovať s kartou

1. Prečítaj kartu celú, aj otázky na obhajobu.
2. Vetva: `git switch -c meno/tyzden-XX-nazov`.
3. Nájdi svoje funkcie (`@TASK tvoje_meno`) a telo píš medzi `/* @BEGIN */` a `/* @END */`.
4. Prompt z karty skopíruj do AI. AI ti má pomôcť pochopiť a skontrolovať riešenie, nie ho napísať za teba.
5. `make` (bez varovaní) a testy z karty.
6. Commit zo svojho účtu, pull request na `main`, Michal skontroluje kód.
7. Zápis do denníka.

## Závislosti

Kým sú cudzie funkcie iba stuby, časť cudzích testov zlyháva. Dôležité sú kontroly, ktoré uvádza tvoja karta.

| Funkcie | Potrebujú |
|---|---|
| všetko s otázkou na hráča | `get_user_choice` (Ondrej, 2) |
| mapa, udalosti, opotrebenie | `rand_range`, `chance` (Ondrej, 2) |
| presun, oprava, záchrana, zosuv | `advance_turn` (Kryštof, 4) |
| presun, zosuv, koniec hry | `vehicle_can_drive`, `fuel_cost` (Ondrej, 4) |
| porucha motora | `repair_vehicle` (Matej, 4) |

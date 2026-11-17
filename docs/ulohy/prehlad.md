# Prehľad kariet úloh

Karty sú v súlade s `docs/plan-projektu.md`. Každá funkcia označená `@TASK` (56 funkcií) je na niektorej karte. Odhad je **1 – 2 hodiny na človeka a týždeň**.

Michalove časti sú v kostre hotové (sú to ťažšie časti, na ktorých ostatní stavajú). Michal ich má vedieť vysvetliť a kontroluje kód ostatných.

| Týždeň | Michal (hotové v kostre) | Kryštof | Ondrej | Matej |
|---|---|---|---|---|
| 2 (9. 11. – 15. 11.) | `rescue.h`, `Makefile` | [dátové štruktúry](krystof/tyzden-02-datove-struktury.md) | [čítanie vstupu](ondrej/tyzden-02-citanie-vstupu.md), [náhoda a seed](ondrej/tyzden-02-nahoda-a-seed.md) | [testovací rámec](matej/tyzden-02-testovaci-ramec.md) |
| 3 (16. 11. – 22. 11.) | `map.c`, `main.c`, `movement.c` | [názvy enumov](krystof/tyzden-03-nazvy-enumov.md), [výpis stavu](krystof/tyzden-03-vypis-stavu.md) | [menu](ondrej/tyzden-03-menu.md) | [testy mapy](matej/tyzden-03-testy-mapy.md) |
| 4 (23. 11. – 29. 11.) | presun a prepojenie (`movement.c`, `main.c`) | [voda, jedlo, sily](krystof/tyzden-04-zasoby-a-sily.md) | [palivo a opotrebenie](ondrej/tyzden-04-palivo-a-opotrebenie.md) | [oprava vozidla](matej/tyzden-04-oprava-vozidla.md) |
| 5 (30. 11. – 6. 12.) | `endgame.c` | [záchrana preživších](krystof/tyzden-05-prezivsi.md) | [záverečné hodnotenie](ondrej/tyzden-05-zaverecne-hodnotenie.md) | [testy konca hry](matej/tyzden-05-testy-konca-hry.md) |
| 6 (7. 12. – 13. 12.) | `events.c` (výber, odpočet, zemetrasenie) | [porucha motora](krystof/tyzden-06-porucha-motora.md) | [zosuv: pravidlá](ondrej/tyzden-06-zosuv-pravidla.md), [zosuv: dialóg](ondrej/tyzden-06-zosuv-dialog.md) | [testy udalostí](matej/tyzden-06-testy-udalosti.md) |
| 7 (14. 12. – 20. 12.) | preklad vo Visual Studiu, kontrola kódu | [vyváženie](krystof/tyzden-07-vyvazenie.md) | [vyváženie](ondrej/tyzden-07-vyvazenie.md) | [scenáre zo zadania](matej/tyzden-07-scenare-zo-zadania.md) |
| 8 (21. 12. – 27. 12.) | finálna kontrola, odovzdanie | návod na hranie v README | návod na preklad v README | finálny prehľad testov |

V 8. týždni nie sú karty, lebo README už obsahuje oba návody. Kryštof a Ondrej ho iba skontrolujú a doplnia podľa skutočnosti.

## Ako pracovať s kartou

1. Prečítaj kartu celú, aj pravidlá a otázky na obhajobu.
2. Vytvor si vetvu: `git switch -c meno/tyzden-XX-nazov`.
3. Otvor súbor z karty a nájdi funkcie so značkou `@TASK tvoje_meno`. Telo píš medzi `/* @BEGIN */` a `/* @END */`.
4. Na pomoc s AI použi prompt z karty. AI ti má pomôcť pochopiť a skontrolovať riešenie, nie ho napísať za teba.
5. `make` (bez varovaní) a testy z karty.
6. Commit zo svojho účtu, pull request na `main`, Michal skontroluje kód.
7. Zápis do svojho denníka.

## Poradie a závislosti

Testy niektorých funkcií prejdú až vtedy, keď sú hotové aj iné. Napríklad `test_movement` potrebuje palivo (Ondrej, týždeň 4) aj kroky (Kryštof, týždeň 4). Kým sú cudzie funkcie iba stuby, časť cudzích testov zlyháva. **Dôležité sú kontroly, ktoré uvádza tvoja karta.**

| Funkcie | Potrebujú |
|---|---|
| všetko, čo číta vstup | `get_user_choice` (Ondrej, 2) |
| mapa, udalosti, opotrebenie | `rand_range`, `chance` (Ondrej, 2) |
| presun, oprava, záchrana, zosuv | `game_advance_turn` (Kryštof, 4) |
| presun, zosuv | `vehicle_can_drive`, `fuel_cost` (Ondrej, 4) |
| porucha motora | `repair_vehicle` (Matej, 4) |

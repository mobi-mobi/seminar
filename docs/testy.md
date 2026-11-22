# Testy

Automatické testy: `make test` (z koreňa projektu). Každý program vypíše `OK` alebo `FAIL` pri každej kontrole a na konci súčet. Ručné scenáre: `./rescue SEED < tests/inputs/SUBOR.txt`.

## 13 scenárov zo zadania

| ID | Scenár zo zadania | Postup | Očakávaný výsledok | Kde | Stav |
|---|---|---|---|---|---|
| 1 | Spustenie programu | `./rescue 42 < tests/inputs/scenar_01.txt` | vypíše sa seed, štartové zásoby (palivo 100, voda 20, jedlo 10), miesto a smery | ručne | |
| 2 | Hráč zvolí dostupný smer | testovacia mapa, presun na sever | tím je v Lese, palivo −8, 1 krok | `test_map` | OK |
| 3 | Cesta, ktorá neexistuje | testovacia mapa, presun na juh | presun odmietnutý, celý stav hry bez zmeny | `test_map` | OK |
| 4 | Pomoc preživším | Les (3 ľudia, 1 zranený), odpoveď `1` | zachránení +3, zdravotnícky materiál −2 | `test_survivors` | OK |
| 5 | Pokračovať ďalej | to isté, odpoveď `2` | nikto sa nezapočíta, ľudia zostanú | `test_survivors` | OK |
| 6 | Udalosť poškodí vozidlo | zemetrasenie, porucha motora | stav vozidla klesne, pri poruche motor nejde | `test_events` | OK |
| 7 | Oprava vozidla | stav 60 %, oprava | stav 80 %, opravárenský materiál −3 | `test_team` | OK |
| 8 | Palivo klesne na nulu | palivo 0, presun | vozidlo nejde, tím ide pešo (−10 % síl, 2 kroky) | `test_map` | OK |
| 9 | Známy seed | rovnaký seed → rovnaká náhoda a mapa; celá hra 2× `./rescue 199 < tests/inputs/scenar_09.txt`, porovnať (`cmp`) | rovnaký priebeh aj udalosti | `test_utils`, `test_map` + ručne | OK / |
| 10 | Ďalšie zemetrasenie | zemetrasenie na testovacej a náhodných mapách | zablokuje sa cesta alebo zhorší miesto, mapa zostane súvislá | `test_events` | OK |
| 11 | Neplatný vstup | písmená, prázdny riadok, obrovské číslo, EOF; `./rescue 42 < tests/inputs/scenar_11.txt` | `Neplatna volba, zadaj cislo 1-6.`, hra pokračuje | `test_utils` + ručne | OK / |
| 12 | Záchrana a návrat | `./rescue 262 < tests/inputs/scenar_12.txt`; `check_game_over` | `Vysledok: USPECH` a štatistiky | `test_team` + ručne | OK / |
| 13 | Tím stratí možnosť pokračovať | `./rescue 135 < tests/inputs/scenar_13.txt`; `check_game_over` | `Vysledok: NEUSPECH`, `Dovod: Tim nemoze pokracovat …` | `test_team` + ručne | OK / |

Stĺpec „Stav“ pri ručných scenároch vyplní Matej v 7. týždni.

## Konce hry: seed a vstup

| Koniec | Seed | Vstup (čísla po riadkoch) | Súbor |
|---|---|---|---|
| úspech | 262 | `2 1 1` | `tests/inputs/koniec_uspech.txt` |
| prerušenie | 42 | `6` | `tests/inputs/koniec_prerusenie.txt` |
| vyčerpaný tím | 199 | `3 4 3 4 2 1 1 2 4 2 3 1 2 2 2 1 2 1` | `tests/inputs/koniec_vycerpanie.txt` |
| tím nemôže pokračovať | 135 | `4 2 3 1 3 4 2 3 4 3 1 3 4 3 4 1 3 2 4 3 3 1 2` | `tests/inputs/koniec_uviaznutie.txt` |
| časový limit | – | v hre sa nedá dosiahnuť (R11), overuje `test_team` | – |

## Automatické testy

| Program | Čo testuje | Kontrol |
|---|---|---|
| `test_utils` | vstup (písmená, prázdny riadok, obrovské číslo, číslo s textom, dlhý riadok, EOF), `rand_range`, `chance`, seed, `clamp` | 8 |
| `test_map` | pre seedy 1 – 1000: 6 – 10 miest, základňa, obojsmerné cesty, súvislosť, preživší na ≥ 2 miestach; rovnaký seed; presun | 12 |
| `test_team` | palivo, opotrebenie, pojazdnosť, voda/jedlo/sily, oprava, všetky výsledky hry | 25 |
| `test_survivors` | pomoc, pokračovať, nedostatok materiálu | 4 |
| `test_events` | pauza po udalosti, zemetrasenie, zosuv (všetky voľby), porucha motora | 12 |
| **spolu** | | **61** |

## Ďalšie kontroly (22. 11. 2026)

- preklad bez varovaní: gcc 16 a clang 23 s `-std=c99 -Wall -Wextra -pedantic -Werror`,
- testy a 400 náhodných hier s nezmyselným vstupom pod AddressSanitizer a UndefinedBehaviorSanitizer bez chyby.

# Týždeň 5 – Testy konca hry

**Kto:** Matej · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš testy, ktoré overia každý dôvod neúspechu a rozpoznanie uviaznutia.

Plán, týždeň 5: „testy záchrany a všetkých podmienok konca hry“. Zadanie, riziko: „může vzniknout situace, kdy už není možné pokračovat, ale program to nerozpozná“. `check_game_over` napísal Michal (`src/endgame.c`), takže tvoje testy majú prejsť.

## Čo presne napísať

Súbor: `tests/test_endgame.c`

```c
static void test_failures(void);

static void test_stuck(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- každý test začni `setup_test_game(&gs);` (pevná mapa je opísaná v `tests/test_helpers.h`)
- `test_failures`: `RESULT_ABORTED`, stav vozidla 0 → `RESULT_VEHICLE_DESTROYED`, sily 0 → `RESULT_EXHAUSTED`, `steps = MAX_STEPS + 1` → `RESULT_TIME_LIMIT`
- `test_stuck`: tím v Lese (`gs.current = 1`), palivo 0, sily 10 → nedá sa pokračovať, výsledok `RESULT_NO_FUEL`; so silami 11 hra beží
- `test_stuck`: pokazené vozidlo, 0 materiálu, sily 5 → `RESULT_STUCK`; s 3 materiálu hra beží (oprava pomôže)
- pravidlá uviaznutia sú v `docs/rozhodnutia.md`, R19

## Príklad

```c
setup_test_game(&gs);
gs.team.strength = 0;
CHECK(check_game_over(&gs) == RESULT_EXHAUSTED, "sily 0 %: vycerpany tim");
```

## Testy, ktoré musia prejsť

- `tests/test_endgame`: všetky kontroly

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_endgame && ./tests/test_endgame   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- nastav iba jednu vec, ktorú testuješ, ostatné nechaj zo `setup_test_game`
- hraničné hodnoty: sily 10 vs. 11 (chôdza stojí 10 %)

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore tests/test_endgame.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
static void test_failures(void);

static void test_stuck(void);

Pravidla, ktore musia funkcie splnat:
- každý test začni `setup_test_game(&gs);` (pevná mapa je opísaná v `tests/test_helpers.h`)
- `test_failures`: `RESULT_ABORTED`, stav vozidla 0 → `RESULT_VEHICLE_DESTROYED`, sily 0 → `RESULT_EXHAUSTED`, `steps = MAX_STEPS + 1` → `RESULT_TIME_LIMIT`
- `test_stuck`: tím v Lese (`gs.current = 1`), palivo 0, sily 10 → nedá sa pokračovať, výsledok `RESULT_NO_FUEL`; so silami 11 hra beží
- `test_stuck`: pokazené vozidlo, 0 materiálu, sily 5 → `RESULT_STUCK`; s 3 materiálu hra beží (oprava pomôže)
- pravidlá uviaznutia sú v `docs/rozhodnutia.md`, R19

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/endgame.h, tests/test_helpers.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo zničené vozidlo a časový limit testuješ iba nastavením stavu, a nie hraním? (R11)
2. Aký je rozdiel medzi „došlo palivo“ a „uviaznutie“?
3. Prečo je hranica pri silách „viac ako 10 %“?
4. Prečo má úspech prednosť pred neúspechmi? Ktorý test to overuje?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

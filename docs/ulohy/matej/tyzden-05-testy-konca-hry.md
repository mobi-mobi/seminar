# Týždeň 5 – Testy konca hry

**Kto:** Matej · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš testy, ktoré overia každý výsledok hry a rozpoznanie, že tím nemôže pokračovať.

Plán, týždeň 5: „testy všetkých podmienok konca hry“. Riziko zo zadania: „může vzniknout situace, kdy už není možné pokračovat, ale program to nerozpozná“. `check_game_over` napísal Michal, takže testy majú prejsť.

## Čo presne spraviť

Súbor: `tests/test_team.c`

```c
static void test_game_over(void);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- každý prípad začni `setup_test_game(&gs);` (mapa je nakreslená v `tests/test.h`)
- na základni bez zachránených → `RUNNING`; so zachráneným → `SUCCESS` aj pri silách 0 (prednosť)
- mimo základne, sily 0 → `EXHAUSTED`; `result = ABORTED` → `ABORTED`; `steps = MAX_STEPS + 1` → `TIME_LIMIT`
- v Lese, palivo 0, sily 10 → `STUCK`; sily 11 → `RUNNING`; sily 10, pokazené vozidlo s materiálom → `RUNNING` (dá sa opraviť)
- pravidlá sú v `docs/rozhodnutia.md`, R19 a R20

## Príklad

```c
setup_test_game(&gs);
gs.rescued = 1;
CHECK(check_game_over(&gs) == SUCCESS, "Scenar 12: na zakladni so zachranenym je uspech");
```

## Testy

- `tests/test_team`: tvoje kontroly sú `OK`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- nastav iba to, čo testuješ, ostatné nechaj zo `setup_test_game`
- hraničné hodnoty: sily 10 a 11 (chôdza stojí 10 %)

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore tests/test_team.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
static void test_game_over(void);

Pravidla:
- každý prípad začni `setup_test_game(&gs);` (mapa je nakreslená v `tests/test.h`)
- na základni bez zachránených → `RUNNING`; so zachráneným → `SUCCESS` aj pri silách 0 (prednosť)
- mimo základne, sily 0 → `EXHAUSTED`; `result = ABORTED` → `ABORTED`; `steps = MAX_STEPS + 1` → `TIME_LIMIT`
- v Lese, palivo 0, sily 10 → `STUCK`; sily 11 → `RUNNING`; sily 10, pokazené vozidlo s materiálom → `RUNNING` (dá sa opraviť)
- pravidlá sú v `docs/rozhodnutia.md`, R19 a R20

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test.h a src/team.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo má úspech prednosť pred neúspechmi?
2. Kedy tím „nemôže pokračovať“? Prečo je hranica pri silách 10 %?
3. Prečo časový limit testuješ nastavením krokov, a nie hraním? (R11)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

# Týždeň 3 – Testy mapy

**Kto:** Matej · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš kontroly, ktoré pre 1000 seedov overia základňu a obojsmerné cesty, a test, že rovnaký seed dá rovnakú mapu.

Plán, týždeň 3: „testy mapy: počet lokácií, základňa v strede, cesty obojsmerné, rovnaký seed = rovnaká mapa“. Mapu napísal Michal a v kostre je hotová, takže tvoje testy majú hneď prejsť.

## Čo presne spraviť

Súbor: `tests/test_map.c`

```c
static int check_base(const GameState *gs);

static int check_roads(const GameState *gs);

static void test_same_seed(void);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- `check_base` vráti 1, ak je základňa (`BASE`) na (2, 2), `grid[2][2] == BASE`, terén `TERRAIN_BASE`, stav `SAFE`, bez nebezpečenstva a bez ľudí
- `check_roads` vráti 1, ak pre každé miesto a smer s cestou vedie cesta od suseda späť opačným smerom (`opposite_direction`)
- `test_same_seed`: dvakrát `memset`, `init_random(77)`, `init_map` a `CHECK`, že obe mapy sú rovnaké (`memcmp`)
- `test_many_seeds` (hotová) volá tvoje funkcie pre seedy 1 – 1000

## Príklad

```text
OK   zakladna je v strede, bezpecna, bez prezivsich (seedy 1-1000)
OK   vsetky cesty su obojsmerne (seedy 1-1000)
OK   Scenar 9: rovnaky seed da rovnaku mapu
```

## Testy

- `tests/test_map`: všetky kontroly

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_map && ./tests/test_map
```

## Nápoveda: čo sa v C hodí

- vnorené `for` cez miesta a smery, `return 0;` hneď pri prvej chybe
- `memcmp(&a, &b, sizeof a) == 0` porovná dve štruktúry bajt po bajte

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore tests/test_map.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
static int check_base(const GameState *gs);

static int check_roads(const GameState *gs);

static void test_same_seed(void);

Pravidla:
- `check_base` vráti 1, ak je základňa (`BASE`) na (2, 2), `grid[2][2] == BASE`, terén `TERRAIN_BASE`, stav `SAFE`, bez nebezpečenstva a bez ľudí
- `check_roads` vráti 1, ak pre každé miesto a smer s cestou vedie cesta od suseda späť opačným smerom (`opposite_direction`)
- `test_same_seed`: dvakrát `memset`, `init_random(77)`, `init_map` a `CHECK`, že obe mapy sú rovnaké (`memcmp`)
- `test_many_seeds` (hotová) volá tvoje funkcie pre seedy 1 – 1000

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test.h a src/map.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo testuješ 1000 seedov a nie jeden?
2. Ako overíš, že cesta je obojsmerná? Ukáž na príklade.
3. Prečo sa pred `init_map` volá `memset` a `init_random`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

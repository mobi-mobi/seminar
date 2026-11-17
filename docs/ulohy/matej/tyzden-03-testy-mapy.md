# Týždeň 3 – Testy mapy

**Kto:** Matej · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš kontroly, ktoré pre 1000 seedov overia, že mapa má základňu v strede, obojsmerné cesty a že rovnaký seed dá rovnakú mapu.

Plán, týždeň 3: „testy mapy: počet lokácií, základňa v strede, cesty obojsmerné, rovnaký seed = rovnaká mapa“. Mapu napísal Michal (`src/map.c`) a v kostre je hotová, takže tvoje testy majú hneď prejsť. Ak neprejdú, chyba je buď v teste, alebo v mape. Oboje treba vyriešiť.

## Čo presne napísať

Súbor: `tests/test_map.c`

```c
static int base_ok(const GameState *gs);

static int roads_ok(const GameState *gs);

static void test_same_seed_same_map(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- `base_ok` vráti 1, ak je základňa (index `BASE_INDEX`) na súradniciach (2, 2), `grid[2][2] == 0`, terén `TERRAIN_BASE`, stav `STATE_SAFE`, bez nebezpečenstva a bez preživších
- `roads_ok` vráti 1, ak pre každú lokáciu a každý smer s cestou platí: sused má cestu späť opačným smerom (`opposite_direction`), sused leží na susednom políčku mriežky (`neighbor_cell`) a na začiatku nie je nič zablokované
- `test_same_seed_same_map`: dvakrát `init_random(77); init_game(&gs, 77);` a `CHECK`, že počet lokácií, názvy, terény, preživší a susedia sú rovnakí
- `test_many_seeds` (hotová) volá tvoje funkcie pre seedy 1 – 1000

## Príklad

```text
OK   zakladna je v strede, bezpecna, bez prezivsich (seedy 1-1000)
OK   cesty su obojsmerne a vedu na susedne policko (seedy 1-1000)
OK   rovnaky seed da rovnaku mapu
```

## Testy, ktoré musia prejsť

- `tests/test_map`: všetky kontroly

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_map && ./tests/test_map   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- vnorené `for` cez lokácie a smery
- `strcmp(a, b) == 0` porovná dva texty
- `memcmp` porovná dve polia (napr. `neighbors`) bajt po bajte
- funkcia môže skončiť `return 0;` hneď pri prvej chybe

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore tests/test_map.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
static int base_ok(const GameState *gs);

static int roads_ok(const GameState *gs);

static void test_same_seed_same_map(void);

Pravidla, ktore musia funkcie splnat:
- `base_ok` vráti 1, ak je základňa (index `BASE_INDEX`) na súradniciach (2, 2), `grid[2][2] == 0`, terén `TERRAIN_BASE`, stav `STATE_SAFE`, bez nebezpečenstva a bez preživších
- `roads_ok` vráti 1, ak pre každú lokáciu a každý smer s cestou platí: sused má cestu späť opačným smerom (`opposite_direction`), sused leží na susednom políčku mriežky (`neighbor_cell`) a na začiatku nie je nič zablokované
- `test_same_seed_same_map`: dvakrát `init_random(77); init_game(&gs, 77);` a `CHECK`, že počet lokácií, názvy, terény, preživší a susedia sú rovnakí
- `test_many_seeds` (hotová) volá tvoje funkcie pre seedy 1 – 1000

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test_framework.h, src/map.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo testuješ 1000 seedov a nie jeden?
2. Ako overíš, že cesta je obojsmerná? Ukáž na príklade.
3. Čo by znamenalo, keby test súvislosti zlyhal pre jeden seed?
4. Prečo test nastavuje seed cez `init_random` pred `init_game`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

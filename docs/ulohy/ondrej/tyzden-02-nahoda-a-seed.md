# Týždeň 2 – Náhoda a seed

**Kto:** Ondrej · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 45 min · **AI:** Gemini

## Cieľ

Napíš pomocné funkcie na náhodné čísla, aby rovnaký seed dal vždy rovnakú hru.

Zadanie (povinná funkcia 12 a scenár 9) chce, aby sa dal priebeh hry zopakovať pomocou seedu. Celá hra preto berie náhodu iba z týchto funkcií. Funkcia `clamp` sa používa všade, kde hodnota nesmie klesnúť pod 0 ani stúpnuť nad 100 %.

## Čo presne napísať

Súbor: `src/utils.c`

```c
/* Nastavi generator nahodnych cisel podla seedu. */
void init_random(unsigned int seed);

/* Nahodne cele cislo od min po max (vratane oboch). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %, inak 0. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- `init_random(seed)` nastaví generátor cez `srand(seed)`
- `rand_range(min, max)` vráti číslo od `min` po `max` **vrátane oboch**; ak `max <= min`, vráti `min`
- `chance(percent)` vráti 1 s pravdepodobnosťou `percent` % (napr. `chance(30)` v 30 % prípadov), `chance(0)` nikdy, `chance(100)` vždy
- `chance` musí používať `rand_range`, nie priamo `rand()`, aby všetka náhoda išla jednou cestou
- `clamp(value, min, max)` vráti `min`, ak je hodnota menšia, `max`, ak je väčšia, inak hodnotu

## Príklad

```c
init_random(42);
rand_range(3, 7);    /* napr. 5, vzdy 3 az 7 */
rand_range(4, 4);    /* 4 */
chance(100);         /* 1 */
clamp(-5, 0, 100);   /* 0 */
clamp(150, 0, 100);  /* 100 */
/* init_random(123) dvakrat za sebou -> rovnaka postupnost cisel */
```

## Testy, ktoré musia prejsť

- `tests/test_utils`: `rand_range: …`, `chance(0) …`, `chance(100) …`, `rovnaky seed da rovnaku postupnost cisel`, `clamp: …`
- `tests/test_map`: mapa sa generuje cez tvoje funkcie, `rovnaky seed da rovnaku mapu` prejde až s nimi
- `tests/test_scenarios`: **scenár 9** (rovnaký seed = rovnaký priebeh)

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_utils && ./tests/test_utils   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `rand()` vracia číslo od 0 po `RAND_MAX`; operátor `%` dá zvyšok po delení
- koľko čísel je v rozsahu 3 až 7? (nie 4)
- `chance` sa dá napísať na jeden riadok s `rand_range(1, 100)`

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/utils.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Nastavi generator nahodnych cisel podla seedu. */
void init_random(unsigned int seed);

/* Nahodne cele cislo od min po max (vratane oboch). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %, inak 0. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);

Pravidla, ktore musia funkcie splnat:
- `init_random(seed)` nastaví generátor cez `srand(seed)`
- `rand_range(min, max)` vráti číslo od `min` po `max` **vrátane oboch**; ak `max <= min`, vráti `min`
- `chance(percent)` vráti 1 s pravdepodobnosťou `percent` % (napr. `chance(30)` v 30 % prípadov), `chance(0)` nikdy, `chance(100)` vždy
- `chance` musí používať `rand_range`, nie priamo `rand()`, aby všetka náhoda išla jednou cestou
- `clamp(value, min, max)` vráti `min`, ak je hodnota menšia, `max`, ak je väčšia, inak hodnotu

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/utils.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Čo je seed a prečo rovnaký seed dá rovnakú mapu aj rovnaké udalosti?
2. Ako si overil, že `rand_range(3, 7)` môže vrátiť aj 3 aj 7?
3. Prečo celá hra používa iba `rand_range` a `chance` a nikde priamo `rand()`?
4. Čo by sa stalo, keby niekto zavolal `srand(time(NULL))` uprostred hry?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

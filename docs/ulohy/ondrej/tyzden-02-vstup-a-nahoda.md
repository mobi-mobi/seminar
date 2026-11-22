# Týždeň 2 – Bezpečný vstup a náhoda

**Kto:** Ondrej · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1,5 h · **AI:** Gemini

## Cieľ

Napíš čítanie voľby od hráča, ktoré nikdy nespadne ani sa nezacyklí, a pomocné funkcie pre náhodu.

Každé rozhodnutie v hre ide cez `get_user_choice` (scenár 11, akceptačné kritérium „program korektne odmietne neplatný vstup“). Všetka náhoda ide cez `rand_range` a `chance`, aby rovnaký seed dal rovnakú hru (povinná funkcia 12, scenár 9). `clamp` sa používa všade, kde hodnota nesmie klesnúť pod 0 ani stúpnuť nad 100 %.

## Čo presne spraviť

Súbor: `src/utils.c`

```c
/* Nacita cislo min..max. Pri zlom vstupe sa pyta znova, pri konci vstupu vrati max. */
int get_user_choice(int min, int max);

void init_random(unsigned int seed);

/* Nahodne cislo od min po max (vratane). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- `get_user_choice`: číta sa cez `fgets` do poľa `char line[64]`, číslo sa prevedie cez `strtol` (R8)
- neplatné: písmená (`abc`), prázdny riadok, číslo s textom (`2abc`), číslo mimo `min..max`, obrovské číslo; medzery okolo čísla sú v poriadku
- pri neplatnom vstupe vypíše `Neplatna volba, zadaj cislo X-Y.` a pýta sa znova; pred čítaním vypíše `> ` a zavolá `fflush(stdout)`
- ak je riadok dlhší ako buffer, zvyšok sa zahodí (`getchar` do `\n`) a vstup je neplatný
- **pri konci vstupu (`fgets` vráti `NULL`) vypíše `(koniec vstupu)` a vráti `max`**: posledná voľba každého menu je bezpečná, takže hra skončí
- `init_random(seed)` zavolá `srand(seed)`
- `rand_range(min, max)` vráti číslo od `min` po `max` **vrátane oboch**; ak `max <= min`, vráti `min`
- `chance(percent)` vráti 1 s pravdepodobnosťou `percent` %, musí použiť `rand_range`, nie priamo `rand()`
- `clamp(value, min, max)`: menšie ako `min` → `min`, väčšie ako `max` → `max`, inak hodnota

## Príklad

```text
vstup: abc      -> Neplatna volba, zadaj cislo 1-5.
vstup: 2abc     -> Neplatna volba, zadaj cislo 1-5.
vstup:  3       -> vrati 3
(koniec vstupu) -> vrati 5

rand_range(4, 4) = 4     clamp(-5, 0, 100) = 0     chance(100) = 1
```

## Testy

- `tests/test_utils`: všetky kontroly
- `tests/test_map`: `Scenar 9: rovnaky seed da rovnaku mapu` prejde až s tvojou náhodou

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_utils && ./tests/test_utils
```

## Nápoveda: čo sa v C hodí

- `fgets(line, sizeof line, stdin)` vráti `NULL` pri konci vstupu
- `strtol(line, &end, 10)`: ak `end == line`, nebolo tam číslo; `end` ukazuje na prvý znak za číslom
- `isspace((unsigned char)c)` z `ctype.h` pozná medzeru aj `\n`
- `strchr(line, '\n') == NULL` znamená, že riadok sa nezmestil celý
- `rand() % n` dá číslo od 0 po n − 1; koľko čísel je v rozsahu 3 až 7?

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/utils.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Nacita cislo min..max. Pri zlom vstupe sa pyta znova, pri konci vstupu vrati max. */
int get_user_choice(int min, int max);

void init_random(unsigned int seed);

/* Nahodne cislo od min po max (vratane). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);

Pravidla:
- `get_user_choice`: číta sa cez `fgets` do poľa `char line[64]`, číslo sa prevedie cez `strtol` (R8)
- neplatné: písmená (`abc`), prázdny riadok, číslo s textom (`2abc`), číslo mimo `min..max`, obrovské číslo; medzery okolo čísla sú v poriadku
- pri neplatnom vstupe vypíše `Neplatna volba, zadaj cislo X-Y.` a pýta sa znova; pred čítaním vypíše `> ` a zavolá `fflush(stdout)`
- ak je riadok dlhší ako buffer, zvyšok sa zahodí (`getchar` do `\n`) a vstup je neplatný
- **pri konci vstupu (`fgets` vráti `NULL`) vypíše `(koniec vstupu)` a vráti `max`**: posledná voľba každého menu je bezpečná, takže hra skončí
- `init_random(seed)` zavolá `srand(seed)`
- `rand_range(min, max)` vráti číslo od `min` po `max` **vrátane oboch**; ak `max <= min`, vráti `min`
- `chance(percent)` vráti 1 s pravdepodobnosťou `percent` %, musí použiť `rand_range`, nie priamo `rand()`
- `clamp(value, min, max)`: menšie ako `min` → `min`, väčšie ako `max` → `max`, inak hodnota

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/utils.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo nepoužívaš `scanf("%d", &x)`? Čo by sa stalo pri písmene?
2. Čo vráti `get_user_choice` pri konci vstupu a prečo práve `max`?
3. Ako zistíš, že za číslom je ešte text, napríklad `2abc`?
4. Čo je seed a prečo rovnaký seed dá rovnakú mapu aj udalosti?
5. Prečo celá hra používa `rand_range` a `chance` a nikde priamo `rand()`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

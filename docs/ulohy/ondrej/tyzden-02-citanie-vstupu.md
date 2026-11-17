# Týždeň 2 – Bezpečné čítanie voľby

**Kto:** Ondrej · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1 – 1,5 h · **AI:** Gemini

## Cieľ

Napíš funkciu, ktorá od hráča načíta číslo z menu a nikdy nespadne ani sa nezacyklí, nech hráč zadá čokoľvek.

Každé rozhodnutie v hre (smer, pomoc preživším, zosuv, porucha) ide cez `get_user_choice`. Ak by padla, padne celá hra. Zadanie to výslovne testuje v scenári 11 a v akceptačnom kritériu „program korektne odmietne neplatný vstup“.

## Čo presne napísať

Súbor: `src/utils.c`

```c
/* Skontroluje text jedneho riadku. Ak je v nom cislo v rozsahu, zapise ho
 * do *out a vrati 1, inak vrati 0. */
int parse_choice(const char *text, int min, int max, int *out);

/* Nacita cele cislo v rozsahu min..max. Pri zlom vstupe sa pyta znova.
 * Pri konci vstupu (EOF) vrati max, posledna volba menu je vzdy bezpecna. */
int get_user_choice(int min, int max);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- číta sa iba cez `fgets` do poľa veľkosti `INPUT_BUFFER_SIZE` (64), číslo sa prevedie cez `strtol` (R8)
- `parse_choice` vráti 1 a zapíše číslo do `*out` iba vtedy, keď riadok obsahuje číslo v rozsahu `min..max` a za číslom sú iba medzery alebo koniec riadku
- neplatné sú: písmená (`abc`), prázdny riadok, číslo s textom (`2abc`), číslo mimo rozsahu, obrovské číslo (`99999999999999999999`)
- pri neplatnom vstupe `get_user_choice` vypíše `Neplatna volba, zadaj cislo X-Y.` a pýta sa znova
- pred čítaním vypíše výzvu `> ` a zavolá `fflush(stdout)`
- ak je riadok dlhší ako buffer, zvyšok riadku sa zahodí (číta sa `getchar` do `\n`) a vstup je neplatný
- **pri konci vstupu (EOF, `fgets` vráti `NULL`) funkcia vypíše `(koniec vstupu)` a vráti `max`.** Posledná voľba každého menu je bezpečná, takže hra skončí a nezacyklí sa

## Príklad

```text
vstup:  abc        -> Neplatna volba, zadaj cislo 1-6.
vstup:  (prazdny)  -> Neplatna volba, zadaj cislo 1-6.
vstup:  2abc       -> Neplatna volba, zadaj cislo 1-6.
vstup:  9          -> Neplatna volba, zadaj cislo 1-6.
vstup:   3         -> funkcia vrati 3
(koniec vstupu)    -> funkcia vrati 6 (max)
```

## Testy, ktoré musia prejsť

- `tests/test_utils`: všetky kontroly `parse_choice: …` a `get_user_choice: …` (vstup je v `tests/inputs/vstup_odolnost.txt`)
- `tests/test_scenarios`: **scenár 11** (neplatný vstup) a **scenár 1**

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_utils && ./tests/test_utils   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `fgets(line, sizeof line, stdin)` vráti `NULL` pri EOF
- `strtol(text, &end, 10)`: ak `end == text`, v texte nebolo číslo; `end` ukazuje na prvý znak za číslom
- `isspace((unsigned char)c)` z `ctype.h` pozná medzeru aj `\n`
- `strchr(line, '\n') == NULL` znamená, že riadok sa do bufferu nezmestil celý
- nekonečná slučka `for (;;)` je v poriadku, keď má istý východ (`return`)

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/utils.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Skontroluje text jedneho riadku. Ak je v nom cislo v rozsahu, zapise ho
 * do *out a vrati 1, inak vrati 0. */
int parse_choice(const char *text, int min, int max, int *out);

/* Nacita cele cislo v rozsahu min..max. Pri zlom vstupe sa pyta znova.
 * Pri konci vstupu (EOF) vrati max, posledna volba menu je vzdy bezpecna. */
int get_user_choice(int min, int max);

Pravidla, ktore musia funkcie splnat:
- číta sa iba cez `fgets` do poľa veľkosti `INPUT_BUFFER_SIZE` (64), číslo sa prevedie cez `strtol` (R8)
- `parse_choice` vráti 1 a zapíše číslo do `*out` iba vtedy, keď riadok obsahuje číslo v rozsahu `min..max` a za číslom sú iba medzery alebo koniec riadku
- neplatné sú: písmená (`abc`), prázdny riadok, číslo s textom (`2abc`), číslo mimo rozsahu, obrovské číslo (`99999999999999999999`)
- pri neplatnom vstupe `get_user_choice` vypíše `Neplatna volba, zadaj cislo X-Y.` a pýta sa znova
- pred čítaním vypíše výzvu `> ` a zavolá `fflush(stdout)`
- ak je riadok dlhší ako buffer, zvyšok riadku sa zahodí (číta sa `getchar` do `\n`) a vstup je neplatný
- **pri konci vstupu (EOF, `fgets` vráti `NULL`) funkcia vypíše `(koniec vstupu)` a vráti `max`.** Posledná voľba každého menu je bezpečná, takže hra skončí a nezacyklí sa

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/utils.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo nepoužívaš `scanf("%d", &x)`? Čo by sa stalo, keby hráč zadal písmeno?
2. Čo vráti tvoja funkcia, keď vstup skončí (Ctrl+D / Ctrl+Z), a prečo práve to?
3. Ako zistíš, že za číslom je ešte nejaký text, napríklad `2abc`?
4. Čo sa stane, keď hráč zadá 200 znakov? Prečo sa zvyšok riadku musí zahodiť?
5. Prečo je `parse_choice` samostatná funkcia? Ako ju testuje `test_utils`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

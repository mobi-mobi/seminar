# Týždeň 2 – Testovací rámec a prvý test

**Kto:** Matej · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Porozumej testovaciemu rámcu `CHECK` / `TEST_SUMMARY` a napíš svoj prvý test funkcie `clamp`.

Plán, týždeň 2: „jednoduchý testovací rámec (makro, ktoré vypíše OK / FAIL)“. Rámec je v `tests/test_framework.h` a používajú ho všetky testy. Testy idú do `make test` a overujú, že hra robí to, čo hovorí zadanie.

## Čo presne napísať

Súbor: `tests/test_utils.c`

```c
static void test_clamp(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- prečítaj `tests/test_framework.h` a vysvetli si, čo robí `CHECK(podmienka, "popis")` a `TEST_SUMMARY()`
- `clamp(value, min, max)` vráti `min`, ak je hodnota menšia, `max`, ak je väčšia, inak hodnotu
- napíš aspoň 3 kontroly: hodnota pod minimom, nad maximom, v rozsahu
- popis kontroly má povedať, čo sa overuje, napr. `"clamp: pod minimom vrati minimum"`

## Príklad

```c
CHECK(clamp(-5, 0, 100) == 0, "clamp: pod minimom vrati minimum");
```
Výstup: `OK   clamp: pod minimom vrati minimum`

## Testy, ktoré musia prejsť

- `tests/test_utils`: tvoje tri kontroly `clamp: …` musia byť `OK`

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_utils && ./tests/test_utils   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- makro je text, ktorý preprocesor vloží namiesto `CHECK(…)`; `do { … } while (0)` je trik, aby sa makro správalo ako jeden príkaz
- `__FILE__` a `__LINE__` sú mená súboru a čísla riadku, kde je `CHECK`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore tests/test_utils.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
static void test_clamp(void);

Pravidla, ktore musia funkcie splnat:
- prečítaj `tests/test_framework.h` a vysvetli si, čo robí `CHECK(podmienka, "popis")` a `TEST_SUMMARY()`
- `clamp(value, min, max)` vráti `min`, ak je hodnota menšia, `max`, ak je väčšia, inak hodnotu
- napíš aspoň 3 kontroly: hodnota pod minimom, nad maximom, v rozsahu
- popis kontroly má povedať, čo sa overuje, napr. `"clamp: pod minimom vrati minimum"`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test_framework.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Čo robí makro `CHECK` a prečo je to makro a nie funkcia? (pomôcka: `__LINE__`)
2. Čo vráti testovací program, keď niečo zlyhá, a ako to využíva `make test`?
3. Prečo test overuje aj hraničné hodnoty, nielen „bežné“?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

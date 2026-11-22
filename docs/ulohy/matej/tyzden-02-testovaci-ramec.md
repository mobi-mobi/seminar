# Týždeň 2 – Testovací rámec a prvý test

**Kto:** Matej · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Porozumej testovaciemu rámcu `CHECK` / `TEST_SUMMARY` a napíš svoj prvý test funkcie `clamp`.

Plán, týždeň 2: „jednoduchý testovací rámec (makro, ktoré vypíše OK / FAIL)“. Rámec je v `tests/test.h`, používajú ho všetky testy a spúšťa ich `make test`.

## Čo presne spraviť

Súbor: `tests/test_utils.c`

```c
static void test_clamp(void);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- prečítaj `tests/test.h` a vysvetli si `CHECK(podmienka, "popis")`, `TEST_SUMMARY()`, `setup_test_game` a `set_input`
- napíš aspoň 3 kontroly `clamp`: pod minimom, nad maximom, v rozsahu
- popis má povedať, čo sa overuje, napr. `"clamp: pod minimom vrati minimum"`

## Príklad

```c
CHECK(clamp(-5, 0, 100) == 0, "clamp: pod minimom vrati minimum");
```
Výstup: `OK   clamp: pod minimom vrati minimum`

## Testy

- `tests/test_utils`: tvoje kontroly `clamp: …` sú `OK`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_utils && ./tests/test_utils
```

## Nápoveda: čo sa v C hodí

- makro je text, ktorý preprocesor vloží namiesto `CHECK(…)`; `do { … } while (0)` ho spraví jedným príkazom
- `__FILE__` a `__LINE__` sú meno súboru a číslo riadku, kde je `CHECK`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore tests/test_utils.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
static void test_clamp(void);

Pravidla:
- prečítaj `tests/test.h` a vysvetli si `CHECK(podmienka, "popis")`, `TEST_SUMMARY()`, `setup_test_game` a `set_input`
- napíš aspoň 3 kontroly `clamp`: pod minimom, nad maximom, v rozsahu
- popis má povedať, čo sa overuje, napr. `"clamp: pod minimom vrati minimum"`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Čo robí `CHECK` a prečo je to makro a nie funkcia? (pomôcka: `__LINE__`)
2. Čo vráti testovací program pri chybe a ako to využíva `make test`?
3. Prečo testovať aj hraničné hodnoty?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

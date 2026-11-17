# Týždeň 7 – Scenáre zo zadania

**Kto:** Matej · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1,5 – 2 h · **AI:** Claude

## Cieľ

Dopíš testy scenárov 9, 12 a 13, ktoré spustia celú hru so seedom a pripraveným vstupom, a zapíš výsledky všetkých 13 scenárov do `docs/testy.md`.

Plán, týždeň 7: „prejsť všetkých 13 scenárov zo zadania a zapísať výsledky do docs/testy.md“. Tieto testy spúšťajú skutočný program `./rescue` a hľadajú text v jeho výstupe.

## Čo presne napísať

Súbor: `tests/test_scenarios.c`

```c
static void scenario_09(void);

static void scenario_12(void);

static void scenario_13(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- na spustenie hry použi `run_game_with_input(seed, "tests/inputs/scenar_XX.txt", OUT_DIR "scenar_XX.txt")` a na kontrolu `file_contains` / `files_equal`
- **scenár 9:** dvakrát seed 159 so vstupom `scenar_09.txt` → výstupy sú zhodné (`files_equal`) a obsahujú udalosť (`!!! Zosuv pody`); seed 160 s rovnakým vstupom → výstup je iný
- **scenár 12:** seed 337, vstup `scenar_12.txt` (`1`, `1`, `2`) → výstup obsahuje `Vysledok: USPECH`, `ZAVERECNE HODNOTENIE` a `Zachraneni:`
- **scenár 13:** seed 176, vstup `scenar_13.txt` → `Vysledok: NEUSPECH` a `Dovod: Tim uviazol`
- testy sa spúšťajú z koreňa projektu (`make test`), lebo cesty sú relatívne

## Príklad

Vyskúšaj si ručne:

```sh
make
./rescue 337 < tests/inputs/scenar_12.txt
./rescue 176 < tests/inputs/scenar_13.txt | tail -20
```

## Testy, ktoré musia prejsť

- `tests/test_scenarios`: všetkých 13 scenárov a 6 koncov hry `OK`
- `docs/testy.md`: stĺpec „Stav“ vyplnený podľa skutočného behu

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_scenarios && ./tests/test_scenarios   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `OUT_DIR "scenar_12.txt"`: dva reťazce vedľa seba C spojí do jedného
- `CHECK(a && b && c, "…")` spojí viac podmienok do jednej kontroly
- funkcia `system()` zo `stdlib.h` spustí iný program (pozri `tests/test_helpers.c`)

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore tests/test_scenarios.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
static void scenario_09(void);

static void scenario_12(void);

static void scenario_13(void);

Pravidla, ktore musia funkcie splnat:
- na spustenie hry použi `run_game_with_input(seed, "tests/inputs/scenar_XX.txt", OUT_DIR "scenar_XX.txt")` a na kontrolu `file_contains` / `files_equal`
- **scenár 9:** dvakrát seed 159 so vstupom `scenar_09.txt` → výstupy sú zhodné (`files_equal`) a obsahujú udalosť (`!!! Zosuv pody`); seed 160 s rovnakým vstupom → výstup je iný
- **scenár 12:** seed 337, vstup `scenar_12.txt` (`1`, `1`, `2`) → výstup obsahuje `Vysledok: USPECH`, `ZAVERECNE HODNOTENIE` a `Zachraneni:`
- **scenár 13:** seed 176, vstup `scenar_13.txt` → `Vysledok: NEUSPECH` a `Dovod: Tim uviazol`
- testy sa spúšťajú z koreňa projektu (`make test`), lebo cesty sú relatívne

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test_helpers.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Ako test overí, že rovnaký seed dá rovnaký priebeh? Prečo to platí?
2. Prečo niektoré scenáre testuješ cez funkcie a niektoré spustením celej hry?
3. Ako si našiel seed a vstup, ktoré vedú k výhre alebo k uviaznutiu? (pomôcka: `docs/testy.md`)
4. Ktoré akceptačné kritériá zo zadania tvoje testy pokrývajú?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

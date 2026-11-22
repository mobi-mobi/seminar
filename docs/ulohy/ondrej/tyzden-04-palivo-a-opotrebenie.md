# Týždeň 4 – Palivo a opotrebenie vozidla

**Kto:** Ondrej · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 – 1,5 h · **AI:** Gemini

## Cieľ

Napíš výpočet paliva a opotrebenia pri presune a funkciu, ktorá rozhodne, či vozidlo môže ísť.

Povinné funkcie 2 a 4: pohyb spotrebúva palivo a vozidlo sa poškodzuje. `move_team` (Michal) volá tvoje funkcie pri každom presune. Keď `vehicle_can_drive` vráti 0, tím ide pešo (scenár 8).

## Čo presne spraviť

Súbor: `src/team.c`

```c
/* Ondrej: palivo na presun do lokacie (teren, stav, zosuv). */
int fuel_cost(const Location *loc);

/* Ondrej: opotrebenie vozidla v % pri presune do lokacie (+ nahodnych 0-1 %). */
int wear_cost(const Location *loc);

/* Ondrej: 1, ak motor ide, stav je nad 0 a paliva je aspon fuel_needed. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- palivo podľa terénu cieľa: základňa a cesta 5, dedina 6, les 8, rieka 9, hory 12 (`FUEL_…`)
- opotrebenie: základňa a cesta 1 %, dedina 1 %, les 2 %, rieka 3 %, hory 4 % (`WEAR_…`)
- poškodené miesto (`DAMAGED`): +2 paliva, +1 %; nebezpečné (`DANGEROUS`): +4 paliva, +2 %
- zosuv na mieste (`HAZARD_LANDSLIDE`): +2 paliva; poškodená cesta (`HAZARD_BROKEN_ROAD`): +1 % opotrebenia (R7)
- k opotrebeniu sa pridá náhodných 0 až 1 % (`rand_range(0, 1)`), palivo je bez náhody
- `vehicle_can_drive`: 1 iba keď motor nie je pokazený, stav je nad 0 a palivo je aspoň `fuel_needed`

## Príklad

```text
les, bezpecny                   -> palivo 8,  opotrebenie 2 alebo 3
hory, nebezpecne, zosuv         -> palivo 12 + 4 + 2 = 18
rieka, nebezpecna, posk. cesta  -> opotrebenie 3 + 2 + 1 + (0 az 1)
palivo 50, cesta za 51          -> vehicle_can_drive = 0
```

## Testy

- `tests/test_team`: kontroly `palivo: …`, `opotrebenie: …`, `s 50 palivom …`, `pokazene vozidlo nejde`, `vozidlo na 0 % nejde`
- `tests/test_map`: `Scenar 2: presun do lesa vozidlom …`, `Scenar 8: …`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- `if / else if` podľa `loc->terrain`, potom podľa `loc->state`
- parameter je `const Location *loc`, k položkám cez `loc->terrain`

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/team.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Ondrej: palivo na presun do lokacie (teren, stav, zosuv). */
int fuel_cost(const Location *loc);

/* Ondrej: opotrebenie vozidla v % pri presune do lokacie (+ nahodnych 0-1 %). */
int wear_cost(const Location *loc);

/* Ondrej: 1, ak motor ide, stav je nad 0 a paliva je aspon fuel_needed. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);

Pravidla:
- palivo podľa terénu cieľa: základňa a cesta 5, dedina 6, les 8, rieka 9, hory 12 (`FUEL_…`)
- opotrebenie: základňa a cesta 1 %, dedina 1 %, les 2 %, rieka 3 %, hory 4 % (`WEAR_…`)
- poškodené miesto (`DAMAGED`): +2 paliva, +1 %; nebezpečné (`DANGEROUS`): +4 paliva, +2 %
- zosuv na mieste (`HAZARD_LANDSLIDE`): +2 paliva; poškodená cesta (`HAZARD_BROKEN_ROAD`): +1 % opotrebenia (R7)
- k opotrebeniu sa pridá náhodných 0 až 1 % (`rand_range(0, 1)`), palivo je bez náhody
- `vehicle_can_drive`: 1 iba keď motor nie je pokazený, stav je nad 0 a palivo je aspoň `fuel_needed`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/team.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Koľko paliva stojí presun do nebezpečných hôr so zosuvom? Ukáž výpočet.
2. Prečo je náhoda v opotrebení, ale v palive nie? (Pomôcka: `check_game_over` musí poznať presnú cenu dopredu.)
3. Čo urobí hra, keď `vehicle_can_drive` vráti 0? (R6)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

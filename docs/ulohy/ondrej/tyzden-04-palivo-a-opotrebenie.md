# Týždeň 4 – Spotreba paliva a opotrebenie vozidla

**Kto:** Ondrej · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 – 1,5 h · **AI:** Gemini

## Cieľ

Napíš výpočet paliva a opotrebenia pri presune a funkcie, ktoré rozhodnú, či vozidlo ešte môže ísť.

Povinné funkcie 2 a 4: pohyb spotrebúva palivo a vozidlo sa poškodzuje. `game_move` (Michal) tvoje funkcie volá pri každom presune. Funkcia `vehicle_can_drive` rozhoduje, či tím ide vozidlom alebo pešo (scenár 8).

## Čo presne napísať

Súbor: `src/vehicle.c`

```c
/* Palivo na presun do lokacie loc: podla terenu, stavu a nebezpecenstva. */
int fuel_cost(const Location *loc);

/* Opotrebenie vozidla (v %) pri presune do loc. Obsahuje nahodnych 0-1 %. */
int wear_cost(const Location *loc);

/* Poskodi vozidlo o amount %. Stav neklesne pod 0. */
void damage_vehicle(Vehicle *vehicle, int amount);

/* Vrati 1, ak vozidlo funguje a ma aspon fuel_needed paliva. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- palivo podľa terénu cieľa: základňa a cesta `FUEL_ROAD` 5, dedina 6, les 8, rieka 9, hory 12
- opotrebenie podľa terénu: základňa a cesta 1 %, dedina 1 %, les 2 %, rieka 3 %, hory 4 %
- poškodený cieľ: +2 paliva, +1 %; nebezpečný cieľ: +4 paliva, +2 %
- nebezpečenstvo (R7): zosuv `HAZARD_LANDSLIDE` +2 paliva; poškodená cesta `HAZARD_DAMAGED_ROAD` +1 % opotrebenia
- k opotrebeniu sa pridá náhodných 0 až `WEAR_RANDOM_MAX` (1) % cez `rand_range`; palivo je bez náhody
- `damage_vehicle` zníži stav, nikdy pod 0 (použi `clamp`)
- `vehicle_can_drive` vráti 1 iba vtedy, keď motor nie je pokazený (`broken == 0`), stav je väčší ako 0 a palivo je aspoň `fuel_needed`

## Príklad

```text
les, bezpecny                  -> palivo 8,  opotrebenie 2 alebo 3
hory, nebezpecne, zosuv        -> palivo 12 + 4 + 2 = 18
rieka, nebezpecna, posk. cesta -> opotrebenie 3 + 2 + 1 + (0 az 1) = 6 alebo 7
vozidlo: palivo 50, cesta za 51 -> vehicle_can_drive = 0
```

## Testy, ktoré musia prejsť

- `tests/test_vehicle`: všetky kontroly
- `tests/test_movement`: `presun vozidlom do lesa`, `les stoji 8 paliva` …
- `tests/test_scenarios`: **scenár 2** (presun mení palivo), **scenár 8** (palivo na nule)

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_vehicle && ./tests/test_vehicle   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `switch (loc->terrain)` s `case` pre každý terén a `default` pre cestu a základňu
- `if / else if` pre stav lokácie
- parameter je `const Location *loc`, k položkám sa pristupuje cez `loc->terrain`

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/vehicle.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Palivo na presun do lokacie loc: podla terenu, stavu a nebezpecenstva. */
int fuel_cost(const Location *loc);

/* Opotrebenie vozidla (v %) pri presune do loc. Obsahuje nahodnych 0-1 %. */
int wear_cost(const Location *loc);

/* Poskodi vozidlo o amount %. Stav neklesne pod 0. */
void damage_vehicle(Vehicle *vehicle, int amount);

/* Vrati 1, ak vozidlo funguje a ma aspon fuel_needed paliva. */
int vehicle_can_drive(const Vehicle *vehicle, int fuel_needed);

Pravidla, ktore musia funkcie splnat:
- palivo podľa terénu cieľa: základňa a cesta `FUEL_ROAD` 5, dedina 6, les 8, rieka 9, hory 12
- opotrebenie podľa terénu: základňa a cesta 1 %, dedina 1 %, les 2 %, rieka 3 %, hory 4 %
- poškodený cieľ: +2 paliva, +1 %; nebezpečný cieľ: +4 paliva, +2 %
- nebezpečenstvo (R7): zosuv `HAZARD_LANDSLIDE` +2 paliva; poškodená cesta `HAZARD_DAMAGED_ROAD` +1 % opotrebenia
- k opotrebeniu sa pridá náhodných 0 až `WEAR_RANDOM_MAX` (1) % cez `rand_range`; palivo je bez náhody
- `damage_vehicle` zníži stav, nikdy pod 0 (použi `clamp`)
- `vehicle_can_drive` vráti 1 iba vtedy, keď motor nie je pokazený (`broken == 0`), stav je väčší ako 0 a palivo je aspoň `fuel_needed`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/vehicle.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Koľko paliva stojí presun do nebezpečných hôr so zosuvom? Ukáž výpočet.
2. Prečo je v opotrebení náhoda, ale v palive nie? (Pomôcka: `team_can_continue` musí vedieť presnú cenu dopredu.)
3. Čo urobí hra, keď `vehicle_can_drive` vráti 0? (R6, scenár 8)
4. Prečo `damage_vehicle` používa `clamp` a čo by sa stalo bez neho?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

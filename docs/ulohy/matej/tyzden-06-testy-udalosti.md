# Týždeň 6 – Testy udalostí

**Kto:** Matej · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš testy odpočtu po udalosti a zemetrasenia.

Plán, týždeň 6: „testy udalostí, overenie, že rovnaký seed dá rovnaký priebeh“. Zadanie, scenár 10: „změní se stav alespoň části oblasti“. Udalosti napísal Michal (`src/events.c`), takže tvoje testy majú prejsť.

## Čo presne napísať

Súbor: `tests/test_events.c`

```c
static void test_cooldown(void);

static void test_earthquake(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- odpočet (R10): pri `event_cooldown = 2` vrátia dve volania `event_should_happen` 0 a odpočet klesne na 1 a potom na 0
- zemetrasenie poškodí vozidlo o 8 až 20 % (`quake_damage_vehicle` vráti veľkosť)
- `quake_block_road` zablokuje cestu v oboch smeroch (over `blocked` u oboch lokácií, `opposite_direction`)
- keď sú všetky cesty zablokované, `quake_block_road` vráti 0
- `quake_worsen_location` niekedy zhorší stav (skús viac seedov) a nikdy nezmení základňu; bezpečná lokácia sa zmení na poškodenú a dostane nebezpečenstvo

## Príklad

```c
gs.event_cooldown = EVENT_COOLDOWN;
CHECK(!event_should_happen(&gs) && gs.event_cooldown == 1, "1. presun po udalosti: bez udalosti");
```

## Testy, ktoré musia prejsť

- `tests/test_events`: všetky kontroly

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_events && ./tests/test_events   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- náhodu v teste ovládneš cez `init_random(seed)` pred volaním
- `while (quake_block_road(&gs, &loc, &dir)) { }` zablokuje všetko
- `for (seed = 1; seed <= 50; seed++)`, keď hľadáš prípad, ktorý nastane iba niekedy

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore tests/test_events.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
static void test_cooldown(void);

static void test_earthquake(void);

Pravidla, ktore musia funkcie splnat:
- odpočet (R10): pri `event_cooldown = 2` vrátia dve volania `event_should_happen` 0 a odpočet klesne na 1 a potom na 0
- zemetrasenie poškodí vozidlo o 8 až 20 % (`quake_damage_vehicle` vráti veľkosť)
- `quake_block_road` zablokuje cestu v oboch smeroch (over `blocked` u oboch lokácií, `opposite_direction`)
- keď sú všetky cesty zablokované, `quake_block_road` vráti 0
- `quake_worsen_location` niekedy zhorší stav (skús viac seedov) a nikdy nezmení základňu; bezpečná lokácia sa zmení na poškodenú a dostane nebezpečenstvo

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/events.h, src/map.h, tests/test_helpers.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Ako testuješ niečo, čo je náhodné? Prečo tvoje testy dávajú vždy rovnaký výsledok?
2. Prečo je po udalosti odpočet dvoch presunov?
3. Ako si overil, že zablokovaná cesta je neprejazdná z oboch strán?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

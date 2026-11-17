# Týždeň 3 – Prevody enumov na text

**Kto:** Kryštof · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 30 – 45 min · **AI:** Claude

## Cieľ

Napíš funkcie, ktoré prevedú terén, stav miesta, nebezpečenstvo a smer na text pre výpis.

Výpisy (tvoja ďalšia karta), zemetrasenie aj hlavné menu potrebujú tieto texty. Je to najjednoduchšia úloha, aby si si vyskúšal `switch` a návratovú hodnotu `const char *`.

## Čo presne napísať

Súbor: `src/display.c`

```c
const char *terrain_name(Terrain terrain);

const char *state_name(LocationState state);

const char *hazard_name(Hazard hazard);

const char *direction_name(Direction dir);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- terén: `zakladna`, `cesta`, `dedina`, `les`, `rieka`, `hory`
- stav: `bezpecna`, `poskodena`, `nebezpecna`
- nebezpečenstvo: `ziadne`, `poskodena cesta`, `poziar`, `zosuv pody`
- smer: `sever`, `juh`, `vychod`, `zapad`
- pre neznámu hodnotu vráť `"?"`
- bez diakritiky

## Príklad

```c
terrain_name(TERRAIN_FOREST)  /* "les" */
hazard_name(HAZARD_FIRE)      /* "poziar" */
direction_name(DIR_WEST)      /* "zapad" */
```

## Testy, ktoré musia prejsť

- `tests/test_display`: všetky kontroly

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_display && ./tests/test_display   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `switch (terrain) { case TERRAIN_BASE: return "zakladna"; … }`
- za `switch` daj `return "?";`, aby funkcia vždy niečo vrátila
- textový reťazec v úvodzovkách je konštantný, preto návratový typ `const char *`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/display.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
const char *terrain_name(Terrain terrain);

const char *state_name(LocationState state);

const char *hazard_name(Hazard hazard);

const char *direction_name(Direction dir);

Pravidla, ktore musia funkcie splnat:
- terén: `zakladna`, `cesta`, `dedina`, `les`, `rieka`, `hory`
- stav: `bezpecna`, `poskodena`, `nebezpecna`
- nebezpečenstvo: `ziadne`, `poskodena cesta`, `poziar`, `zosuv pody`
- smer: `sever`, `juh`, `vychod`, `zapad`
- pre neznámu hodnotu vráť `"?"`
- bez diakritiky

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/display.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo funkcia vracia `const char *` a nie `char *`?
2. Prečo je za `switch` ešte `return "?";`?
3. Kde všade v hre sa tieto funkcie používajú?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

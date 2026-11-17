# Týždeň 3 – Výpis stavu tímu a lokácie

**Kto:** Kryštof · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš výpis stavu výpravy, aktuálnej lokácie a dostupných smerov, ktorý hráč vidí po každom kroku.

Zadanie, scenár 1: „zobrazí se základní stav“; ukážka „Nacházíte se na základně. Dostupné směry: sever, východ.“ Herná slučka v `main.c` volá tvoje funkcie na začiatku každého ťahu.

## Čo presne napísať

Súbor: `src/display.c`

```c
/* Vypise zasoby, stav vozidla, sily timu a pocet krokov. */
void print_status(const GameState *gs);

/* Vypise aktualnu lokaciu: nazov, teren, stav, nebezpecenstvo, prezivsich. */
void print_location(const GameState *gs);

/* Vypise smery z aktualnej lokacie, zablokovane s oznacenim. */
void print_directions(const GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- stav: krok, palivo, voda, jedlo, zdravotnícky materiál, opravárenský materiál, stav vozidla (a `(PORUCHA MOTORA)`, ak je pokazené), sily tímu, počet zachránených
- **riadok so zásobami sa musí začínať presne** `Palivo: 100 | Voda: 20 | Jedlo: 10` (hľadá ho test scenára 1)
- na základni: `Nachadzate sa na zakladni.`; inak `Nachadzate sa: NAZOV (teren), stav: …, nebezpecenstvo: …`
- ak sú na mieste preživší: `Prezivsi na mieste: N (z toho zraneni: M)`
- smery: nadpis `Dostupne smery:` a pre každý existujúci smer riadok s číslom voľby (1 – 4), názvom smeru a cieľovou lokáciou; zablokovaný smer má na konci ` (ZABLOKOVANE)`
- smer, ktorým cesta nevedie (`NO_LOCATION`), sa nevypisuje

## Príklad

```text
--- Stav vypravy (krok 1) ---
Palivo: 92 | Voda: 19 | Jedlo: 10 | Zdrav. material: 15 | Opravarensky material: 10
Vozidlo: 98 % | Sily timu: 95 % | Zachraneni: 0
Nachadzate sa: Hlboky Jarok (dedina), stav: poskodena, nebezpecenstvo: poziar
Prezivsi na mieste: 1 (z toho zraneni: 0)
Dostupne smery:
  1 sever  -> Spaleny Haj
  2 juh    -> Zakladna
  4 zapad  -> Horna Lehota (ZABLOKOVANE)
```

## Testy, ktoré musia prejsť

- `tests/test_scenarios`: **scenár 1** (hľadá `Palivo: 100 | Voda: 20 | Jedlo: 10` a `Dostupne smery`)
- ručne: `./rescue 42`

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_scenarios && ./tests/test_scenarios   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `const Location *loc = &gs->locations[gs->current];` skráti zápis
- `for (d = 0; d < NUM_DIRECTIONS; d++)` cez všetky smery, `continue` preskočí neexistujúci
- `%-6s` zarovná text na 6 znakov, `%%` vypíše `%`
- podmienený text: `gs->vehicle.broken ? " (PORUCHA MOTORA)" : ""`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/display.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Vypise zasoby, stav vozidla, sily timu a pocet krokov. */
void print_status(const GameState *gs);

/* Vypise aktualnu lokaciu: nazov, teren, stav, nebezpecenstvo, prezivsich. */
void print_location(const GameState *gs);

/* Vypise smery z aktualnej lokacie, zablokovane s oznacenim. */
void print_directions(const GameState *gs);

Pravidla, ktore musia funkcie splnat:
- stav: krok, palivo, voda, jedlo, zdravotnícky materiál, opravárenský materiál, stav vozidla (a `(PORUCHA MOTORA)`, ak je pokazené), sily tímu, počet zachránených
- **riadok so zásobami sa musí začínať presne** `Palivo: 100 | Voda: 20 | Jedlo: 10` (hľadá ho test scenára 1)
- na základni: `Nachadzate sa na zakladni.`; inak `Nachadzate sa: NAZOV (teren), stav: …, nebezpecenstvo: …`
- ak sú na mieste preživší: `Prezivsi na mieste: N (z toho zraneni: M)`
- smery: nadpis `Dostupne smery:` a pre každý existujúci smer riadok s číslom voľby (1 – 4), názvom smeru a cieľovou lokáciou; zablokovaný smer má na konci ` (ZABLOKOVANE)`
- smer, ktorým cesta nevedie (`NO_LOCATION`), sa nevypisuje

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/display.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Ako zistíš, ktorým smerom cesta vedie a ktorým nie?
2. Prečo sa zablokovaný smer vypisuje, hoci sa ním nedá ísť?
3. Prečo výpis nič nemení v stave hry (parameter je `const GameState *`)?
4. Prečo je číslo smeru vo výpise `d + 1`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

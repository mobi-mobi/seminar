# Týždeň 3 – Výpis stavu a miesta

**Kto:** Kryštof · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš výpis stavu výpravy a aktuálneho miesta s dostupnými smermi, ktorý hráč vidí v každom ťahu.

Scenár 1: „zobrazí se základní stav“. Ukážka zo zadania: „Nacházíte se na základně. Dostupné směry: sever, východ.“ Herná slučka v `main.c` volá tvoje funkcie na začiatku každého ťahu.

## Čo presne spraviť

Súbor: `src/display.c`

```c
/* Krystof: zasoby, vozidlo, sily, kroky, zachraneni. */
void print_status(const GameState *gs);

/* Krystof: aktualna lokacia, prezivsi a dostupne smery. */
void print_location(const GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- stav: krok, palivo, voda, jedlo, zdravotnícky a opravárenský materiál, stav vozidla (pri poruche `(PORUCHA MOTORA)`), sily tímu, počet zachránených
- na základni `Nachadzate sa na zakladni.`, inak `Nachadzate sa: NAZOV (teren), stav: …, nebezpecenstvo: …`
- názvy: terén `zakladna, cesta, dedina, les, rieka, hory`; stav `bezpecna, poskodena, nebezpecna`; nebezpečenstvo `ziadne, poskodena cesta, poziar, zosuv pody`; smer `sever, juh, vychod, zapad`
- ak sú na mieste preživší: `Prezivsi na mieste: N (z toho zraneni: M)`
- `Dostupne smery:` a riadok pre každý existujúci smer: číslo voľby (1 – 4), smer, cieľ; zablokovaný má na konci ` (ZABLOKOVANE)`; smer bez cesty (`NO_ROAD`) sa nevypisuje
- riadky `Palivo: …` a `Nachadzate sa…` musia zostať v tomto tvare, číta ich bot (`tools/bot.py`)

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

## Testy

- ručne: `make && ./rescue 42` (scenár 1)
- `python3 tools/bot.py --seeds 20` musí dobehnúť

```sh
make test        # vsetky testy (spustaj z korena projektu)
make rescue && ./rescue
```

## Nápoveda: čo sa v C hodí

- pole textov: `const char *terrains[] = { "zakladna", "cesta", … };` a `terrains[loc->terrain]` (poradie ako v `enum`)
- `const Location *loc = &gs->locations[gs->current];` skráti zápis
- `for (d = 0; d < 4; d++)`, číslo voľby je `d + 1`
- `%-6s` zarovná text, `%%` vypíše `%`, podmienený text: `cond ? " (ZABLOKOVANE)" : ""`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/display.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Krystof: zasoby, vozidlo, sily, kroky, zachraneni. */
void print_status(const GameState *gs);

/* Krystof: aktualna lokacia, prezivsi a dostupne smery. */
void print_location(const GameState *gs);

Pravidla:
- stav: krok, palivo, voda, jedlo, zdravotnícky a opravárenský materiál, stav vozidla (pri poruche `(PORUCHA MOTORA)`), sily tímu, počet zachránených
- na základni `Nachadzate sa na zakladni.`, inak `Nachadzate sa: NAZOV (teren), stav: …, nebezpecenstvo: …`
- názvy: terén `zakladna, cesta, dedina, les, rieka, hory`; stav `bezpecna, poskodena, nebezpecna`; nebezpečenstvo `ziadne, poskodena cesta, poziar, zosuv pody`; smer `sever, juh, vychod, zapad`
- ak sú na mieste preživší: `Prezivsi na mieste: N (z toho zraneni: M)`
- `Dostupne smery:` a riadok pre každý existujúci smer: číslo voľby (1 – 4), smer, cieľ; zablokovaný má na konci ` (ZABLOKOVANE)`; smer bez cesty (`NO_ROAD`) sa nevypisuje
- riadky `Palivo: …` a `Nachadzate sa…` musia zostať v tomto tvare, číta ich bot (`tools/bot.py`)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/display.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Ako funguje `terrains[loc->terrain]`? Prečo musí poradie textov sedieť s `enum`?
2. Ako zistíš, ktorým smerom cesta vedie?
3. Prečo sa vypisuje aj zablokovaný smer?
4. Prečo je parameter `const GameState *`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

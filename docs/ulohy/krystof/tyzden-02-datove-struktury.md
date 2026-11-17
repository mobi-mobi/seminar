# Týždeň 2 – Dátové štruktúry (s Michalom)

**Kto:** Kryštof · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Porozumej dátovým štruktúram hry v `src/rescue.h` a over, že obsahujú všetko, čo si hra musí pamätať.

`rescue.h` navrhli Michal a Kryštof spolu (plán, týždeň 2). Všetky moduly s ním pracujú, preto sa po milníku M1 mení iba po dohode celého tímu.

## Čo presne napísať

Súbor `src/rescue.h` je hotový. Tvoja úloha:

1. Prečítaj `rescue.h` a k týmto štruktúram si vlastnými slovami poznač, na čo slúži každá položka: `Location`, `Team`, `Vehicle`, `Stats`, `GameState`.
2. Porovnaj ich so svojím zoznamom z týždňa 1 (`docs/zoznam-dat.md`). Chýba niečo? Je tam niečo navyše? Zapíš to do denníka.
3. Nájdi v `rescue.h` konštanty pre štartové zásoby a over, že sedia so zadaním (100 / 20 / 15 / 10).
4. Nakresli si (na papier) pevnú testovaciu mapu z `tests/test_helpers.h` a zapíš, aké hodnoty majú `neighbors` pri základni.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- stav celej hry je v jednej štruktúre `GameState`, ktorá sa odovzdáva ako `GameState *gs`; žiadne globálne premenné
- susedia lokácie sú indexy do poľa `locations`, `-1` (`NO_LOCATION`) znamená, že cesta neexistuje
- každé číslo z pravidiel je pomenovaná konštanta (`#define`)

## Príklad

```c
gs->locations[gs->current].neighbors[DIR_NORTH]   /* index lokacie na sever, alebo -1 */
gs->team.water                                     /* zasoba vody */
gs->vehicle.broken                                 /* 1 = porucha motora */
```

## Testy, ktoré musia prejsť

- `make test`: všetky testy používajú tieto štruktúry

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_movement && ./tests/test_movement   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `typedef struct { … } Meno;`, `typedef enum { … } Meno;`, `#define`, pole štruktúr, dvojrozmerné pole `grid[y][x]`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v C. V timovom projekte (textova hra "Zachranna vyprava po katastrofe") mame hlavickovy subor rescue.h so strukturami a enumami. Vysvetli mi prosim po jednom: co je typedef struct, typedef enum, preco sa pouziva #define namiesto cisel, a co znamena kazda struktura v tomto subore. Potom mi poloz 5 otazok, aby si overil, ze tomu rozumiem.

<sem vloz obsah src/rescue.h>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo je celý stav hry v jednej štruktúre `GameState` a nie v globálnych premenných?
2. Ako sú v dátach uložené cesty medzi lokáciami? Čo znamená `-1`?
3. Čo je `enum` a prečo je `Terrain` enum a nie text?
4. Prečo je `grid[y][x]` a nie `grid[x][y]`?
5. Na čo slúži `Stats` a kde sa z neho čerpá na konci hry?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

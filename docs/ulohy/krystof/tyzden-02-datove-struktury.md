# Týždeň 2 – Dátové štruktúry (s Michalom)

**Kto:** Kryštof · **Kedy:** 9. 11. – 15. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Porozumej dátovým štruktúram v `src/rescue.h` a over, že obsahujú všetko, čo si hra musí pamätať.

`rescue.h` navrhli Michal a Kryštof spolu (plán, týždeň 2). Používajú ho všetky súbory, preto sa po milníku M1 mení iba po dohode celého tímu.

## Čo presne spraviť

`src/rescue.h` je hotový. Tvoja úloha:

1. Ku každej položke `Location`, `Team`, `Vehicle` a `GameState` si vlastnými slovami poznač, na čo slúži.
2. Porovnaj so svojím zoznamom z týždňa 1 (`docs/zoznam-dat.md`) a rozdiely zapíš do denníka.
3. Over štartové konštanty so zadaním (100 / 20 / 15 / 10).
4. Nakresli si testovaciu mapu z `tests/test.h` a zapíš, aké hodnoty má `neighbors` pri základni.

## Pravidlá

- stav celej hry je v `GameState`, funkcie dostávajú `GameState *gs`, žiadne globálne premenné
- susedia miesta sú indexy do poľa `locations`, `NO_ROAD` (−1) znamená, že cesta neexistuje
- každé číslo z pravidiel je pomenovaná konštanta (`#define`)

## Príklad

```c
gs->locations[gs->current].neighbors[NORTH]   /* kto je na sever, alebo -1 */
gs->team.water                                 /* zasoba vody */
gs->vehicle.broken                             /* 1 = porucha motora */
```

## Testy

- `make test`: všetky testy tieto štruktúry používajú

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_map && ./tests/test_map
```

## Nápoveda: čo sa v C hodí

- `typedef struct`, `typedef enum`, `#define`, pole štruktúr, dvojrozmerné pole `grid[y][x]`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v C. V timovom projekte (textova hra "Zachranna vyprava po katastrofe") mame hlavickovy subor rescue.h so strukturami a enumami. Vysvetli mi po jednom: typedef struct, typedef enum, preco #define namiesto cisel, a co znamena kazda struktura v tomto subore. Potom mi poloz 5 otazok, aby si overil, ze tomu rozumiem.

<sem vloz obsah src/rescue.h>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo je celý stav hry v jednej štruktúre a nie v globálnych premenných?
2. Ako sú uložené cesty medzi miestami? Čo znamená −1?
3. Čo je `enum` a prečo je terén `enum` a nie text?
4. Prečo sa do funkcií posiela ukazovateľ `GameState *` a nie celá štruktúra?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

# Týždeň 4 – Voda, jedlo a sily tímu

**Kto:** Kryštof · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš odohranie kroku (spotreba vody a jedla, strata síl pri nedostatku) a upozornenia na nízke zásoby.

Povinné funkcie 3 a 9: stav tímu určujú voda, jedlo a sily; vyčerpanie zdroja musí mať dôsledok. Každá akcia (presun, záchrana, oprava, zosuv) volá `advance_turn`, takže od nej závisí takmer celá hra.

## Čo presne spraviť

Súbor: `src/team.c`

```c
/* Krystof: odohra count krokov (voda, jedlo, strata sil pri nedostatku). */
void advance_turn(GameState *gs, int count);

/* Krystof: upozornenia na nizke zasoby. */
void print_warnings(const GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- pre každý z `count` krokov: `gs->steps++`, voda −1, každý druhý krok (`steps % 2 == 0`) jedlo −1; nikdy pod 0
- ak je **po spotrebe** voda alebo jedlo na 0, sily −20 % (`HUNGER_STRENGTH`), nikdy pod 0 (R13)
- upozornenie pri 5 a menej (`LOW_SUPPLY`): `POZOR: Zasoby vody su takmer vycerpane.` a podobne pre jedlo, zdravotnícky materiál a palivo
- pri nulovej vode alebo jedle aj veta, že tím každým krokom slabne (R28)

## Príklad

```text
voda 20, jedlo 10
po 1. kroku: voda 19, jedlo 10
po 2. kroku: voda 18, jedlo 9
voda 0, sily 100 -> po kroku sily 80
sily 15, jedlo 0 -> po kroku sily 0 (nie -5)
```

## Testy

- `tests/test_team`: kontroly `1. krok …`, `2. krok …`, `bez vody …`, `sily neklesnu pod 0`
- `tests/test_map`, `tests/test_survivors`, `tests/test_events`: kontroly krokov

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- `for` slučka cez kroky, operátor `%` pre „každý druhý“
- `Team *team = &gs->team;` skráti zápis
- `clamp(team->strength - HUNGER_STRENGTH, 0, 100)`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/team.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Krystof: odohra count krokov (voda, jedlo, strata sil pri nedostatku). */
void advance_turn(GameState *gs, int count);

/* Krystof: upozornenia na nizke zasoby. */
void print_warnings(const GameState *gs);

Pravidla:
- pre každý z `count` krokov: `gs->steps++`, voda −1, každý druhý krok (`steps % 2 == 0`) jedlo −1; nikdy pod 0
- ak je **po spotrebe** voda alebo jedlo na 0, sily −20 % (`HUNGER_STRENGTH`), nikdy pod 0 (R13)
- upozornenie pri 5 a menej (`LOW_SUPPLY`): `POZOR: Zasoby vody su takmer vycerpane.` a podobne pre jedlo, zdravotnícky materiál a palivo
- pri nulovej vode alebo jedle aj veta, že tím každým krokom slabne (R28)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/team.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Kedy presne tím začne strácať sily? Ukáž na príklade s vodou 1.
2. Prečo zásoby nesmú klesnúť pod 0? (zadanie: „zdroje nesmí klesnout pod povolené minimum“)
3. Ako dlho najviac môže hra trvať pri 20 vode? (`docs/vyvazenie.md`)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

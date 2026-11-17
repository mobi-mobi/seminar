# Týždeň 4 – Voda, jedlo, sily a kroky

**Kto:** Kryštof · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš odohranie kroku: spotrebu vody a jedla, stratu síl pri nedostatku a upozornenia na nízke zásoby.

Povinné funkcie 3 a 9: stav tímu určujú voda, jedlo a sily; vyčerpanie zdroja musí mať dôsledok. Každá akcia v hre (presun, záchrana, oprava …) volá `game_advance_turn`, preto od tejto funkcie závisí takmer celá hra.

## Čo presne napísať

Súbor: `src/supplies.c`

```c
/* Znizi sily timu o amount %, najmenej na 0. */
void lose_strength(Team *team, int amount);

/* Odohra jeden krok: voda -1, kazdy druhy krok jedlo -1,
 * bez vody alebo jedla tim straca 20 % sil. */
void advance_one_step(GameState *gs);

/* Odohra count krokov (niektore akcie trvaju 2 kroky). */
void game_advance_turn(GameState *gs, int count);

/* Vrati 1, ak je zasoba nizka (5 a menej). */
int supply_is_low(int amount);

/* Vypise upozornenia na nizke zasoby. */
void print_supply_warnings(const GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- jeden krok: `stats.steps` +1, voda −1 (`WATER_PER_STEP`), každý druhý krok (`steps % FOOD_EVERY_STEPS == 0`) jedlo −1; voda ani jedlo neklesnú pod 0
- ak je **po spotrebe** voda alebo jedlo na 0, sily −20 % (`HUNGER_STRENGTH_LOSS`), nikdy pod 0 (R13)
- `lose_strength` zníži sily, najmenej na 0 (`clamp`)
- `game_advance_turn(gs, n)` zavolá `advance_one_step` n-krát
- nízka zásoba je 5 a menej (`LOW_SUPPLY_LIMIT`)
- upozornenia: `POZOR: Zasoby vody su takmer vycerpane.`, to isté pre jedlo, zdravotnícky materiál a palivo; pri nulovej vode alebo jedle aj veta, že tím každým krokom slabne (R28)

## Príklad

```text
voda 20, jedlo 10, krok 0
po 1. kroku: voda 19, jedlo 10
po 2. kroku: voda 18, jedlo 9
voda 0, sily 100 -> po kroku sily 80
sily 15, jedlo 0  -> po kroku sily 0 (nie -5)
```

## Testy, ktoré musia prejsť

- `tests/test_supplies`: všetky kontroly
- `tests/test_movement`, `tests/test_repair`, `tests/test_survivors`: kontroly krokov (`… je jeden krok`)
- `tests/test_scenarios`: „Koniec hry koniec_vycerpanie“

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_supplies && ./tests/test_supplies   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- operátor `%` (zvyšok po delení) zistí každý druhý krok
- `Team *team = &gs->team;` skráti zápis
- `for` slučka v `game_advance_turn`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/supplies.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Znizi sily timu o amount %, najmenej na 0. */
void lose_strength(Team *team, int amount);

/* Odohra jeden krok: voda -1, kazdy druhy krok jedlo -1,
 * bez vody alebo jedla tim straca 20 % sil. */
void advance_one_step(GameState *gs);

/* Odohra count krokov (niektore akcie trvaju 2 kroky). */
void game_advance_turn(GameState *gs, int count);

/* Vrati 1, ak je zasoba nizka (5 a menej). */
int supply_is_low(int amount);

/* Vypise upozornenia na nizke zasoby. */
void print_supply_warnings(const GameState *gs);

Pravidla, ktore musia funkcie splnat:
- jeden krok: `stats.steps` +1, voda −1 (`WATER_PER_STEP`), každý druhý krok (`steps % FOOD_EVERY_STEPS == 0`) jedlo −1; voda ani jedlo neklesnú pod 0
- ak je **po spotrebe** voda alebo jedlo na 0, sily −20 % (`HUNGER_STRENGTH_LOSS`), nikdy pod 0 (R13)
- `lose_strength` zníži sily, najmenej na 0 (`clamp`)
- `game_advance_turn(gs, n)` zavolá `advance_one_step` n-krát
- nízka zásoba je 5 a menej (`LOW_SUPPLY_LIMIT`)
- upozornenia: `POZOR: Zasoby vody su takmer vycerpane.`, to isté pre jedlo, zdravotnícky materiál a palivo; pri nulovej vode alebo jedle aj veta, že tím každým krokom slabne (R28)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/supplies.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Kedy presne tím začne strácať sily? Ukáž na príklade s vodou 1.
2. Prečo zásoby nesmú klesnúť pod 0? (zadanie: „zdroje nesmí klesnout pod povolené minimum“)
3. Ako zistíš „každý druhý krok“?
4. Prečo je `game_advance_turn` samostatná funkcia a kto ju volá?
5. Ako dlho najviac môže hra trvať pri 20 vode? (pomôcka: `docs/vyvazenie.md`)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

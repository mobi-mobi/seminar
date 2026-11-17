# Týždeň 6 – Porucha motora

**Kto:** Kryštof · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš udalosť poruchy motora a rozhodnutie hráča: opraviť, pokračovať pešo, alebo prerušiť výpravu.

Zadanie, „Nouzová situace“: „Motor přestal fungovat … pokusit se vozidlo opravit / pokračovat pěšky / přerušit výpravu.“ Scenár 6 (udalosť poškodí vozidlo). `run_random_event` (Michal) volá `handle_engine_failure`.

## Čo presne napísať

Súbor: `src/event_engine.c`

```c
/* Motor prestane fungovat: stav -5 az -15 % (najmenej zostane 1 %).
 * Vrati velkost poskodenia. */
int engine_failure_start(GameState *gs);

/* Vypise moznosti a vrati volbu: 1 opravit, 2 pokracovat pesky, 3 prerusit. */
int ask_engine_choice(const GameState *gs);

/* Cela porucha motora aj s vypisom. */
void handle_engine_failure(GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- porucha: stav vozidla −5 až −15 % (`rand_range(ENGINE_DAMAGE_MIN, ENGINE_DAMAGE_MAX)`), najmenej zostane 1 % (`ENGINE_MIN_CONDITION`), `vehicle.broken = 1`
- funkcia vráti, o koľko sa stav znížil
- voľby (`ENGINE_REPAIR`, `ENGINE_WALK`, `ENGINE_ABORT`): `1` opraviť (3 materiálu, šanca 75 %), `2` pokračovať pešo (−10 % síl a 2 kroky za presun), `3` prerušiť výpravu
- oprava volá hotovú `repair_vehicle` (Matej) a `print_repair_result`; ak sa podarí (`REPAIR_OK`), `stats.crises` +1
- pešo: vozidlo zostane pokazené, tím pri ďalších presunoch pôjde pešo sám (R17), opraviť sa dá aj neskôr voľbou 5
- prerušiť: `gs->result = RESULT_ABORTED`

## Príklad

```text
!!! Motor prestal fungovat! Stav vozidla -9 % (91 %). !!!
Mate 10 opravarenskeho materialu. Co urobite?
  1 - pokusit sa vozidlo opravit (3 materialu, sanca 75 %)
  2 - pokracovat pesky (-10 % sil a 2 kroky za presun)
  3 - prerusit vypravu
```

## Testy, ktoré musia prejsť

- `tests/test_events`: `porucha motora: …`
- `tests/test_scenarios`: **scenár 6** (porucha zníži stav a vozidlo nejde)

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_events && ./tests/test_events   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `clamp(stav - poskodenie, ENGINE_MIN_CONDITION, MAX_PERCENT)`
- `switch` na voľbu hráča; v `default` vetve prerušenie
- `RepairResult r = repair_vehicle(gs);` a potom `if (r == REPAIR_OK)`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/event_engine.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Motor prestane fungovat: stav -5 az -15 % (najmenej zostane 1 %).
 * Vrati velkost poskodenia. */
int engine_failure_start(GameState *gs);

/* Vypise moznosti a vrati volbu: 1 opravit, 2 pokracovat pesky, 3 prerusit. */
int ask_engine_choice(const GameState *gs);

/* Cela porucha motora aj s vypisom. */
void handle_engine_failure(GameState *gs);

Pravidla, ktore musia funkcie splnat:
- porucha: stav vozidla −5 až −15 % (`rand_range(ENGINE_DAMAGE_MIN, ENGINE_DAMAGE_MAX)`), najmenej zostane 1 % (`ENGINE_MIN_CONDITION`), `vehicle.broken = 1`
- funkcia vráti, o koľko sa stav znížil
- voľby (`ENGINE_REPAIR`, `ENGINE_WALK`, `ENGINE_ABORT`): `1` opraviť (3 materiálu, šanca 75 %), `2` pokračovať pešo (−10 % síl a 2 kroky za presun), `3` prerušiť výpravu
- oprava volá hotovú `repair_vehicle` (Matej) a `print_repair_result`; ak sa podarí (`REPAIR_OK`), `stats.crises` +1
- pešo: vozidlo zostane pokazené, tím pri ďalších presunoch pôjde pešo sám (R17), opraviť sa dá aj neskôr voľbou 5
- prerušiť: `gs->result = RESULT_ABORTED`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/event_engine.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo porucha motora nezníži stav vozidla pod 1 %? (pomôcka: čo by sa stalo pri 0 %)
2. Prečo porucha nenastane, keď je vozidlo už pokazené? Kde sa to rieši?
3. Aké sú následky každej z troch volieb?
4. Prečo „prerušiť“ je posledná voľba?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

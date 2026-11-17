# Týždeň 5 – Záchrana preživších

**Kto:** Kryštof · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš záchranu preživších: zdraví idú vždy, zranení iba vtedy, keď stačí zdravotnícky materiál, a dialóg s hráčom.

Povinná funkcia 5, scenáre 4 a 5 a ukážka zo zadania: „Našli jste skupinu přeživších … poskytnout pomoc / pokračovat dál“. `main.c` volá `handle_survivors`, keď tím príde na miesto s ľuďmi.

## Čo presne napísať

Súbor: `src/survivors.c`

```c
/* Kolko zranenych sa da osetrit, ked kazdy stoji 2 zdravotnickeho materialu. */
int treatable_injured(int injured, int medkit);

/* Zachrani ludi na aktualnej lokacii. Zdravi idu vzdy, zraneni podla
 * materialu. Ak sa niekto zachranil, trva to jeden krok. Vrati pocet. */
int rescue_survivors(GameState *gs);

/* Opyta sa hraca: 1 = poskytnut pomoc, 2 = pokracovat dalej. */
int ask_help_survivors(const GameState *gs);

/* Cely dialog pri prezivsich: otazka, zachrana a vypis vysledku. */
void handle_survivors(GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- `location.survivors` sú všetci ľudia na mieste, `location.injured` z toho zranení; zdraví = `survivors - injured`
- zdraví sa zachránia vždy; každý zranený stojí 2 zdravotníckeho materiálu (`MEDKIT_PER_INJURED`)
- ak materiál nestačí, zachráni sa toľko zranených, koľko sa dá; ostatní zostanú na mieste
- po záchrane sa zníži `survivors` aj `injured` na mieste, zvýši sa `stats.rescued` a minie sa materiál
- ak sa niekto zachránil, je to 1 krok (`game_advance_turn(gs, 1)`); ak nikto, krok to nie je
- dialóg: `1` poskytnúť pomoc, `2` pokračovať ďalej (`SURVIVORS_HELP`, `SURVIVORS_CONTINUE`); pri „pokračovať“ sa nič nemení
- dialóg vypíše počet ľudí, počet zranených a koľko materiálu tím má

## Príklad

```text
Les: 3 ludia, 1 zraneny, material 15 -> zachrani 3, material 13
Dedina: 2 zraneni, material 3        -> zachrani 1, material 1, 1 zostava
material 0, iba zraneni             -> zachrani 0, nie je to krok
```

## Testy, ktoré musia prejsť

- `tests/test_survivors`: všetky kontroly
- `tests/test_scenarios`: **scenár 4** (pomoc, vstup `1`) a **scenár 5** (pokračovať, vstup `2`), **scenár 12**

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_survivors && ./tests/test_survivors   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `treatable_injured`: celočíselné delenie `medkit / MEDKIT_PER_INJURED` a menšie z dvoch čísel
- `Location *loc = &gs->locations[gs->current];`: cez ukazovateľ meníš priamo lokáciu v hre
- `get_user_choice(SURVIVORS_HELP, SURVIVORS_CONTINUE)`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/survivors.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Kolko zranenych sa da osetrit, ked kazdy stoji 2 zdravotnickeho materialu. */
int treatable_injured(int injured, int medkit);

/* Zachrani ludi na aktualnej lokacii. Zdravi idu vzdy, zraneni podla
 * materialu. Ak sa niekto zachranil, trva to jeden krok. Vrati pocet. */
int rescue_survivors(GameState *gs);

/* Opyta sa hraca: 1 = poskytnut pomoc, 2 = pokracovat dalej. */
int ask_help_survivors(const GameState *gs);

/* Cely dialog pri prezivsich: otazka, zachrana a vypis vysledku. */
void handle_survivors(GameState *gs);

Pravidla, ktore musia funkcie splnat:
- `location.survivors` sú všetci ľudia na mieste, `location.injured` z toho zranení; zdraví = `survivors - injured`
- zdraví sa zachránia vždy; každý zranený stojí 2 zdravotníckeho materiálu (`MEDKIT_PER_INJURED`)
- ak materiál nestačí, zachráni sa toľko zranených, koľko sa dá; ostatní zostanú na mieste
- po záchrane sa zníži `survivors` aj `injured` na mieste, zvýši sa `stats.rescued` a minie sa materiál
- ak sa niekto zachránil, je to 1 krok (`game_advance_turn(gs, 1)`); ak nikto, krok to nie je
- dialóg: `1` poskytnúť pomoc, `2` pokračovať ďalej (`SURVIVORS_HELP`, `SURVIVORS_CONTINUE`); pri „pokračovať“ sa nič nemení
- dialóg vypíše počet ľudí, počet zranených a koľko materiálu tím má

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/survivors.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Koľko ľudí zachrániš, keď sú na mieste 4 ľudia, 3 zranení a máš 5 materiálu? Prečo?
2. Prečo sa ľudia, ktorých tím nezachránil, nezapočítajú a zostanú na mieste?
3. Prečo záchrana, pri ktorej sa nikto nezachránil, nie je krok?
4. Čo sa stane, keď sa tím na to isté miesto vráti neskôr?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

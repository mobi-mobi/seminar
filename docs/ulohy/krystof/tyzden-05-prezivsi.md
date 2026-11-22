# Týždeň 5 – Záchrana preživších

**Kto:** Kryštof · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 – 1,5 h · **AI:** Claude

## Cieľ

Napíš záchranu preživších: otázku hráčovi a záchranu (zdraví vždy, zranení podľa zdravotníckeho materiálu).

Povinná funkcia 5, scenáre 4 a 5 a ukážka zo zadania: „Našli jste skupinu přeživších… poskytnout pomoc / pokračovat dál“. `main.c` volá tvoju funkciu po každom presune.

## Čo presne spraviť

Súbor: `src/survivors.c`

```c
/* Ak su na mieste prezivsi, opyta sa hraca (pomoct / pokracovat) a zachrani,
 * kolko sa da. Zdravi idu vzdy, kazdy zraneny stoji 2 zdravotnickeho materialu. */
void handle_survivors(GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- ak na mieste nikto nie je (`survivors == 0`), funkcia hneď skončí
- vypíše počet ľudí, počet zranených a koľko materiálu tím má; voľba `1` pomôcť, `2` pokračovať (`get_user_choice(1, 2)`)
- pri `2`: `Pokracujete dalej, ludia zostavaju na mieste.` a nič sa nemení
- zdraví (`survivors - injured`) sa zachránia vždy; každý zranený stojí 2 materiálu (`MEDKIT_PER_INJURED`); ak materiál nestačí, zachráni sa toľko zranených, koľko sa dá
- zníži sa `survivors` a `injured` na mieste, zvýši `gs->rescued`, minie sa materiál
- ak sa niekto zachránil, je to 1 krok (`advance_turn(gs, 1)`); ak nikto, nie je to krok
- vypíše, koľko ľudí sa zachránilo a koľkí zostali

## Príklad

```text
Les: 3 ludia, 1 zraneny, material 15  -> zachrani 3, material 13
Dedina: 2 zraneni, material 3         -> zachrani 1, material 1, 1 zostava
material 0, iba zraneni              -> zachrani 0, nie je to krok
```

## Testy

- `tests/test_survivors`: všetky kontroly (scenáre 4 a 5)

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_survivors && ./tests/test_survivors
```

## Nápoveda: čo sa v C hodí

- `Location *loc = &gs->locations[gs->current];`: cez ukazovateľ meníš priamo miesto v hre
- celočíselné delenie `gs->team.medkit / MEDKIT_PER_INJURED` povie, na koľko zranených materiál stačí
- test ti pripraví odpoveď cez `set_input("1\n")`, takže nemusíš nič písať

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/survivors.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Ak su na mieste prezivsi, opyta sa hraca (pomoct / pokracovat) a zachrani,
 * kolko sa da. Zdravi idu vzdy, kazdy zraneny stoji 2 zdravotnickeho materialu. */
void handle_survivors(GameState *gs);

Pravidla:
- ak na mieste nikto nie je (`survivors == 0`), funkcia hneď skončí
- vypíše počet ľudí, počet zranených a koľko materiálu tím má; voľba `1` pomôcť, `2` pokračovať (`get_user_choice(1, 2)`)
- pri `2`: `Pokracujete dalej, ludia zostavaju na mieste.` a nič sa nemení
- zdraví (`survivors - injured`) sa zachránia vždy; každý zranený stojí 2 materiálu (`MEDKIT_PER_INJURED`); ak materiál nestačí, zachráni sa toľko zranených, koľko sa dá
- zníži sa `survivors` a `injured` na mieste, zvýši `gs->rescued`, minie sa materiál
- ak sa niekto zachránil, je to 1 krok (`advance_turn(gs, 1)`); ak nikto, nie je to krok
- vypíše, koľko ľudí sa zachránilo a koľkí zostali

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/survivors.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Koľko ľudí zachrániš pri 4 ľuďoch, 3 zranených a 5 materiáloch? Prečo?
2. Prečo sa nezachránení ľudia nezapočítajú a zostanú na mieste?
3. Prečo záchrana bez zachráneného nie je krok?
4. Čo sa stane, keď sa tím na miesto vráti neskôr?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

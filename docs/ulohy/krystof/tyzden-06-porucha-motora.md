# Týždeň 6 – Porucha motora

**Kto:** Kryštof · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš udalosť poruchy motora a rozhodnutie hráča: opraviť, pokračovať pešo alebo prerušiť výpravu.

Zadanie, „Nouzová situace“: „Motor přestal fungovat… pokusit se vozidlo opravit / pokračovat pěšky / přerušit výpravu.“ Scenár 6. `run_random_event` (Michal) ťa zavolá, iba keď motor ešte ide.

## Čo presne spraviť

Súbor: `src/events.c`

```c
/* Krystof: motor prestane fungovat, hrac voli opravit / pesky / prerusit. */
void engine_failure(GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- stav vozidla −5 až −15 % (`rand_range(ENGINE_WEAR_MIN, ENGINE_WEAR_MAX)`), najmenej zostane 1 %; `gs->vehicle.broken = 1`
- vypíše o koľko a koľko materiálu tím má; voľba `1` opraviť (3 materiálu, šanca 75 %), `2` pokračovať pešo, `3` prerušiť
- 1: zavolá hotovú `repair_vehicle(gs)` (Matej); ak vráti 1, `gs->crises++`
- 2: vypíše, že tím pokračuje pešo a vozidlo sa dá opraviť neskôr (voľba 5)
- 3: `gs->result = ABORTED`

## Príklad

```text
!!! Motor prestal fungovat! Stav vozidla -9 % (91 %). !!!
Mate 10 opravarenskeho materialu. Co urobite?
  1 - pokusit sa vozidlo opravit (3 materialu, sanca 75 %)
  2 - pokracovat pesky (-10 % sil a 2 kroky za presun)
  3 - prerusit vypravu
```

## Testy

- `tests/test_events`: `Scenar 6: porucha motora …`, `porucha necha aspon 1 % …`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_events && ./tests/test_events
```

## Nápoveda: čo sa v C hodí

- `clamp(gs->vehicle.condition - damage, 1, 100)` nechá aspoň 1 %
- `switch (get_user_choice(1, 3))`, v `default` prerušenie

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/events.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Krystof: motor prestane fungovat, hrac voli opravit / pesky / prerusit. */
void engine_failure(GameState *gs);

Pravidla:
- stav vozidla −5 až −15 % (`rand_range(ENGINE_WEAR_MIN, ENGINE_WEAR_MAX)`), najmenej zostane 1 %; `gs->vehicle.broken = 1`
- vypíše o koľko a koľko materiálu tím má; voľba `1` opraviť (3 materiálu, šanca 75 %), `2` pokračovať pešo, `3` prerušiť
- 1: zavolá hotovú `repair_vehicle(gs)` (Matej); ak vráti 1, `gs->crises++`
- 2: vypíše, že tím pokračuje pešo a vozidlo sa dá opraviť neskôr (voľba 5)
- 3: `gs->result = ABORTED`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/events.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo porucha nenechá vozidlo na 0 %?
2. Prečo porucha nenastane, keď je motor už pokazený? Kde sa to rieši?
3. Aké následky má každá z troch volieb?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

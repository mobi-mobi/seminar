# Týždeň 6 – Testy udalostí

**Kto:** Matej · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš testy pauzy po udalosti a zemetrasenia.

Plán, týždeň 6: „testy udalostí, rovnaký seed = rovnaký priebeh“. Scenáre 6 a 10. Udalosti a zemetrasenie napísal Michal, takže testy majú prejsť.

## Čo presne spraviť

Súbor: `tests/test_events.c`

```c
static void test_pause(void);

static void test_earthquake(void);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- pauza (R10): pri `event_pause = EVENT_PAUSE` dve volania `run_random_event` udalosť nespustia a pauza klesne na 0
- zemetrasenie poškodí vozidlo o 8 až 20 %
- testovacia mapa je strom (každá cesta je jediná), preto sa nezablokuje nič a zhorší sa stav jedného miesta (pomôže `sum_states`)
- na náhodných mapách (seedy 1 – 100) sa niekedy zablokuje cesta (2 značky `blocked`) a mapa je **vždy** súvislá (`map_is_connected`, R21)
- základňa sa nezhorší

## Príklad

```c
gs.event_pause = EVENT_PAUSE;
run_random_event(&gs);
run_random_event(&gs);
CHECK(gs.event_pause == 0 && gs.events == 0, "po udalosti su 2 presuny bez udalosti");
```

## Testy

- `tests/test_events`: tvoje kontroly sú `OK`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_events && ./tests/test_events
```

## Nápoveda: čo sa v C hodí

- náhodu v teste ovládneš cez `init_random(seed)`
- pomocné funkcie `count_blocked` a `sum_states` sú už v súbore

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore tests/test_events.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
static void test_pause(void);

static void test_earthquake(void);

Pravidla:
- pauza (R10): pri `event_pause = EVENT_PAUSE` dve volania `run_random_event` udalosť nespustia a pauza klesne na 0
- zemetrasenie poškodí vozidlo o 8 až 20 %
- testovacia mapa je strom (každá cesta je jediná), preto sa nezablokuje nič a zhorší sa stav jedného miesta (pomôže `sum_states`)
- na náhodných mapách (seedy 1 – 100) sa niekedy zablokuje cesta (2 značky `blocked`) a mapa je **vždy** súvislá (`map_is_connected`, R21)
- základňa sa nezhorší

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a tests/test.h, src/events.h a src/map.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Ako testuješ niečo náhodné? Prečo tvoje testy dávajú vždy rovnaký výsledok?
2. Prečo zemetrasenie nesmie zablokovať cestu, ktorá by miesto odrezala? (R21)
3. Prečo je po udalosti pauza?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

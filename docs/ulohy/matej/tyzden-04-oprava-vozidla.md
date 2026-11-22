# Týždeň 4 – Oprava vozidla

**Kto:** Matej · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš opravu vozidla za opravárenský materiál.

Plán, týždeň 4: „oprava vozidla (stojí materiál, vráti 20 %)“. Scenár 7. Opravu volá hlavné menu (voľba 5) aj porucha motora (Kryštof).

## Čo presne spraviť

Súbor: `src/team.c`

```c
/* Matej: oprava vozidla za opravarensky material. Vypise vysledok.
 * Vrati 1, ak sa oprava podarila, inak 0. */
int repair_vehicle(GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- vozidlo bez poruchy na 100 %: `Vozidlo je v poriadku…`, vráti 0, nič sa nemení
- menej ako 3 materiálu (`REPAIR_COST`): `Nemate dost opravarenskeho materialu…`, vráti 0, nič sa nemení
- inak −3 materiálu a 1 krok (`advance_turn`)
- pokazený motor sa podarí opraviť so 75 % (`chance(REPAIR_BROKEN_CHANCE)`); pri neúspechu `Oprava sa nepodarila…`, vráti 0 (materiál je preč)
- pri úspechu `broken = 0`, stav +20 % (najviac 100), vypíše nový stav, vráti 1

## Príklad

```text
stav 60 %, material 10  -> stav 80 %, material 7, krok +1, vrati 1
stav 95 %               -> stav 100 %
stav 50 %, material 2   -> nic, vrati 0
pokazeny, smola         -> material -3, motor stale nejde, vrati 0
```

## Testy

- `tests/test_team`: kontroly `… netreba opravit …`, `Scenar 7: …`, `… najviac 100 %`, `bez materialu …`, `pokazene vozidlo: …`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- poradie: najprv „netreba“, potom „nemám materiál“, až potom miniem materiál
- `Vehicle *v = &gs->vehicle;`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/team.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Matej: oprava vozidla za opravarensky material. Vypise vysledok.
 * Vrati 1, ak sa oprava podarila, inak 0. */
int repair_vehicle(GameState *gs);

Pravidla:
- vozidlo bez poruchy na 100 %: `Vozidlo je v poriadku…`, vráti 0, nič sa nemení
- menej ako 3 materiálu (`REPAIR_COST`): `Nemate dost opravarenskeho materialu…`, vráti 0, nič sa nemení
- inak −3 materiálu a 1 krok (`advance_turn`)
- pokazený motor sa podarí opraviť so 75 % (`chance(REPAIR_BROKEN_CHANCE)`); pri neúspechu `Oprava sa nepodarila…`, vráti 0 (materiál je preč)
- pri úspechu `broken = 0`, stav +20 % (najviac 100), vypíše nový stav, vráti 1

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/team.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo sa materiál minie aj pri neúspešnej oprave? Je to krok?
2. V akom poradí kontroluješ podmienky a prečo?
3. Ako test overí úspech aj neúspech, keď je v tom náhoda?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

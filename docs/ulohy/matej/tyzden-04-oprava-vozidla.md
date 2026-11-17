# Týždeň 4 – Oprava vozidla

**Kto:** Matej · **Kedy:** 23. 11. – 29. 11. · **Odhad:** 1 h · **AI:** Claude

## Cieľ

Napíš opravu vozidla za opravárenský materiál a výpis jej výsledku.

Plán, týždeň 4: „oprava vozidla (stojí materiál, vráti 20 %)“. Zadanie, scenár 7: „stav vozidla se zlepší a spotřebuje se opravárenský materiál“. Opravu volá hlavné menu (voľba 5) aj porucha motora (Kryštof).

## Čo presne napísať

Súbor: `src/repair.c`

```c
/* Oprava stoji 3 opravarenskeho materialu a vrati 20 % stavu (najviac 100 %).
 * Pokazene vozidlo sa podari opravit so sancou 75 %, material sa minie aj pri
 * neuspechu. Kazdy pokus, pri ktorom sa minul material, je jeden krok. */
RepairResult repair_vehicle(GameState *gs);

/* Vypise vysledok opravy. */
void print_repair_result(const GameState *gs, RepairResult result);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- vozidlo, ktoré nie je pokazené a má 100 %, netreba opraviť → `REPAIR_NOT_NEEDED`, nič sa nemení
- menej ako 3 materiálu (`REPAIR_COST`) → `REPAIR_NO_KIT`, nič sa nemení
- inak sa minú 3 materiálu a je to 1 krok (`game_advance_turn`)
- pokazené vozidlo (`broken`): oprava sa podarí s 75 % (`chance(REPAIR_BROKEN_CHANCE)`); pri neúspechu `REPAIR_FAILED`, materiál je preč, motor stále nejde
- pri úspechu: `broken = 0` a stav +20 % (`REPAIR_AMOUNT`), najviac 100 % → `REPAIR_OK`
- `print_repair_result` vypíše pre každý výsledok vetu (napr. `Oprava sa podarila. Stav vozidla: 80 %.`)

## Príklad

```text
stav 70 %, material 10          -> REPAIR_OK, stav 90 %, material 7, krok +1
stav 95 %                       -> REPAIR_OK, stav 100 %
stav 50 %, material 2           -> REPAIR_NO_KIT
pokazene, stav 60 %, smola      -> REPAIR_FAILED, stav 60 %, material -3
```

## Testy, ktoré musia prejsť

- `tests/test_repair`: všetky kontroly
- `tests/test_scenarios`: **scenár 7**

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_repair && ./tests/test_repair   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- poradie kontrol je dôležité: najprv „netreba“, potom „nemám materiál“, až potom miniem materiál
- `Vehicle *v = &gs->vehicle;`
- `clamp(v->condition + REPAIR_AMOUNT, 0, MAX_PERCENT)`

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/repair.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Oprava stoji 3 opravarenskeho materialu a vrati 20 % stavu (najviac 100 %).
 * Pokazene vozidlo sa podari opravit so sancou 75 %, material sa minie aj pri
 * neuspechu. Kazdy pokus, pri ktorom sa minul material, je jeden krok. */
RepairResult repair_vehicle(GameState *gs);

/* Vypise vysledok opravy. */
void print_repair_result(const GameState *gs, RepairResult result);

Pravidla, ktore musia funkcie splnat:
- vozidlo, ktoré nie je pokazené a má 100 %, netreba opraviť → `REPAIR_NOT_NEEDED`, nič sa nemení
- menej ako 3 materiálu (`REPAIR_COST`) → `REPAIR_NO_KIT`, nič sa nemení
- inak sa minú 3 materiálu a je to 1 krok (`game_advance_turn`)
- pokazené vozidlo (`broken`): oprava sa podarí s 75 % (`chance(REPAIR_BROKEN_CHANCE)`); pri neúspechu `REPAIR_FAILED`, materiál je preč, motor stále nejde
- pri úspechu: `broken = 0` a stav +20 % (`REPAIR_AMOUNT`), najviac 100 % → `REPAIR_OK`
- `print_repair_result` vypíše pre každý výsledok vetu (napr. `Oprava sa podarila. Stav vozidla: 80 %.`)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/repair.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo sa materiál minie aj pri neúspešnej oprave? Je to krok?
2. Prečo oprava vozidla na 100 % nič nestojí?
3. V akom poradí kontroluješ podmienky a prečo práve tak?
4. Ako si v teste overil úspech aj neúspech, keď je v tom náhoda?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

# Týždeň 5 – Záverečné hodnotenie

**Kto:** Ondrej · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 – 1,5 h · **AI:** Gemini

## Cieľ

Napíš výpis záverečného hodnotenia výpravy so všetkými štatistikami zo zadania.

Povinná funkcia 11 a akceptačné kritérium „na konci sa zobrazí súhrn výsledkov“. Hodnotenie sa vypíše vždy, pri výhre aj pri prehre (scenáre 12 a 13).

## Čo presne napísať

Súbor: `src/summary.c`

```c
/* Kratky nazov vysledku: USPECH, NEUSPECH alebo PRERUSENIE. */
const char *result_title(GameResult result);

/* Dovod konca vypravy ako veta. */
const char *result_reason(const GameState *gs);

/* Percento zachranenych zo vsetkych prezivsich na mape. */
int rescued_percent(const Stats *stats);

/* Vypise spotrebovane a zostavajuce zdroje. */
void print_resources(const GameState *gs);

/* Vypise cele zaverecne hodnotenie. */
void print_summary(const GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- `result_title`: `RESULT_SUCCESS` → `USPECH`, `RESULT_ABORTED` → `PRERUSENIE`, `RESULT_RUNNING` → `HRA BEZI`, ostatné → `NEUSPECH`
- `result_reason` vráti vetu pre každý výsledok. Pri `RESULT_NO_FUEL` na nebezpečnom mieste (`STATE_DANGEROUS`) je osobitná hláška so slovami `nebezpecnej zony`
- texty dôvodov musia presne sedieť s testami: `Tim sa vratil na zakladnu so zachranenymi ludmi.`, `Vyprava bola prerusena.`, `Vozidlo bolo znicene.`, `Tim je uplne vycerpany.`, `Doslo palivo a tim nevladze ist pesky.`, `Doslo palivo uprostred nebezpecnej zony a tim nevladze ist pesky.`, `Tim uviazol: nemoze pokracovat vozidlom, pesky ani odstranit prekazku.`, `Vyprava trvala prilis dlho (casovy limit).`
- `rescued_percent` = zachránení × 100 / všetci preživší na mape; ak je na mape 0 ľudí, vráti 0 (žiadne delenie nulou)
- spotrebované = štartová konštanta − zostatok (`START_FUEL - gs->vehicle.fuel`, R23)
- hodnotenie obsahuje: výsledok, dôvod, zachránených (z koľkých, %), palivo, vodu, jedlo, zdravotnícky aj opravárenský materiál (spotrebované aj zostávajúce), stav vozidla, sily tímu, počet krokov, počet náhodných udalostí, zvládnuté krízy a seed
- ak tím niekoho zachránil, ale výsledok nie je úspech, vypíše sa veta `Tim zachranil ludi (N), ale nedostal sa s nimi na zakladnu.`

## Príklad

```text
========== ZAVERECNE HODNOTENIE ==========
Vysledok: USPECH
Dovod: Tim sa vratil na zakladnu so zachranenymi ludmi.
Zachraneni: 3 z 12 (25 %)
Palivo:                 spotrebovane  16, zostava  84
...
Stav vozidla: 95 %
Sily timu: 100 %
Pocet krokov: 3
Nahodne udalosti: 0
Zvladnute krizove situacie: 0
Seed: 337
Zachranna operacia skoncila.
```
Vyskúšaj: `./rescue 337` a zadaj `1`, `1`, `2`.

## Testy, ktoré musia prejsť

- `tests/test_summary`: všetky kontroly
- `tests/test_scenarios`: **scenáre 12 a 13** a všetky „Koniec hry …“ (hľadajú vo výstupe `Vysledok:` a `Dovod:`)

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_summary && ./tests/test_summary   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `switch (gs->result)` s `return "…";` v každom `case`
- `%u` vypíše `unsigned int` (seed), `%3d` zarovná číslo na 3 miesta
- `print_summary` volá ostatné funkcie, nemusí všetko robiť sama

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/summary.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Kratky nazov vysledku: USPECH, NEUSPECH alebo PRERUSENIE. */
const char *result_title(GameResult result);

/* Dovod konca vypravy ako veta. */
const char *result_reason(const GameState *gs);

/* Percento zachranenych zo vsetkych prezivsich na mape. */
int rescued_percent(const Stats *stats);

/* Vypise spotrebovane a zostavajuce zdroje. */
void print_resources(const GameState *gs);

/* Vypise cele zaverecne hodnotenie. */
void print_summary(const GameState *gs);

Pravidla, ktore musia funkcie splnat:
- `result_title`: `RESULT_SUCCESS` → `USPECH`, `RESULT_ABORTED` → `PRERUSENIE`, `RESULT_RUNNING` → `HRA BEZI`, ostatné → `NEUSPECH`
- `result_reason` vráti vetu pre každý výsledok. Pri `RESULT_NO_FUEL` na nebezpečnom mieste (`STATE_DANGEROUS`) je osobitná hláška so slovami `nebezpecnej zony`
- texty dôvodov musia presne sedieť s testami: `Tim sa vratil na zakladnu so zachranenymi ludmi.`, `Vyprava bola prerusena.`, `Vozidlo bolo znicene.`, `Tim je uplne vycerpany.`, `Doslo palivo a tim nevladze ist pesky.`, `Doslo palivo uprostred nebezpecnej zony a tim nevladze ist pesky.`, `Tim uviazol: nemoze pokracovat vozidlom, pesky ani odstranit prekazku.`, `Vyprava trvala prilis dlho (casovy limit).`
- `rescued_percent` = zachránení × 100 / všetci preživší na mape; ak je na mape 0 ľudí, vráti 0 (žiadne delenie nulou)
- spotrebované = štartová konštanta − zostatok (`START_FUEL - gs->vehicle.fuel`, R23)
- hodnotenie obsahuje: výsledok, dôvod, zachránených (z koľkých, %), palivo, vodu, jedlo, zdravotnícky aj opravárenský materiál (spotrebované aj zostávajúce), stav vozidla, sily tímu, počet krokov, počet náhodných udalostí, zvládnuté krízy a seed
- ak tím niekoho zachránil, ale výsledok nie je úspech, vypíše sa veta `Tim zachranil ludi (N), ale nedostal sa s nimi na zakladnu.`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/summary.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Ako počítaš spotrebované palivo? Prečo netreba osobitné počítadlo?
2. Čo by sa stalo pri delení nulou v `rescued_percent`? Kedy by mohlo nastať?
3. Prečo je dôvod „došlo palivo v nebezpečnej zóne“ osobitná hláška a odkiaľ to funkcia vie?
4. Ktoré údaje zo zadania (povinná funkcia 11) tvoje hodnotenie vypisuje?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

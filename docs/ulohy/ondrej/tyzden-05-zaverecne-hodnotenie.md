# Týždeň 5 – Záverečné hodnotenie

**Kto:** Ondrej · **Kedy:** 30. 11. – 6. 12. · **Odhad:** 1 h · **AI:** Gemini

## Cieľ

Napíš výpis záverečného hodnotenia výpravy so všetkými štatistikami zo zadania.

Povinná funkcia 11 a akceptačné kritérium „na konci sa zobrazí súhrn výsledkov“. Hodnotenie sa vypíše vždy, pri výhre aj pri prehre (scenáre 12 a 13).

## Čo presne spraviť

Súbor: `src/display.c`

```c
/* Ondrej: zaverecne hodnotenie vypravy. */
void print_summary(const GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- výsledok: `SUCCESS` → `USPECH`, `ABORTED` → `PRERUSENIE`, inak `NEUSPECH`
- dôvod podľa `gs->result` (poradie ako v `GameResult`): `Hra este bezi.`, `Tim sa vratil na zakladnu so zachranenymi ludmi.`, `Vyprava bola prerusena.`, `Tim je uplne vycerpany.`, `Tim nemoze pokracovat: vozidlo nejde (porucha alebo palivo) a tim nevladze ist pesky.`, `Vyprava trvala prilis dlho (casovy limit).`
- riadky musia začínať `Vysledok: ` a `Dovod: ` (hľadá ich bot aj ručné scenáre)
- zachránení: počet, z koľkých na mape a percentá; ak je na mape 0 ľudí, percentá sú 0 (žiadne delenie nulou)
- ak tím niekoho zachránil, ale výsledok nie je úspech, vypíše sa `Tim zachranil ludi (N), ale nedostal sa s nimi na zakladnu.`
- palivo, voda, jedlo, zdravotnícky a opravárenský materiál: spotrebované (`START_… − zostatok`, R23) aj zostávajúce
- stav vozidla, sily tímu, počet krokov, náhodné udalosti, zvládnuté krízy, seed (`%u`)

## Príklad

```text
========== ZAVERECNE HODNOTENIE ==========
Vysledok: USPECH
Dovod: Tim sa vratil na zakladnu so zachranenymi ludmi.
Zachraneni: 1 z 14 (7 %)
Palivo:                spotrebovane  12, zostava  88
...
Stav vozidla: 95 % | Sily timu: 100 %
Pocet krokov: 3 | Nahodne udalosti: 0 | Zvladnute krizy: 0
Seed: 262
```
Vyskúšaj: `./rescue 262 < tests/inputs/koniec_uspech.txt`

## Testy

- ručne: všetky štyri konce z `docs/testy.md` (`./rescue SEED < tests/inputs/koniec_….txt`)
- `python3 tools/bot.py --seeds 20` musí dobehnúť (číta `Vysledok:` a `Dovod:`)

```sh
make test        # vsetky testy (spustaj z korena projektu)
make rescue && ./rescue
```

## Nápoveda: čo sa v C hodí

- pole textov: `const char *reasons[] = { "…", "…" };` a potom `reasons[gs->result]`
- `%3d` zarovná číslo na 3 miesta, `%%` vypíše `%`

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/display.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Ondrej: zaverecne hodnotenie vypravy. */
void print_summary(const GameState *gs);

Pravidla:
- výsledok: `SUCCESS` → `USPECH`, `ABORTED` → `PRERUSENIE`, inak `NEUSPECH`
- dôvod podľa `gs->result` (poradie ako v `GameResult`): `Hra este bezi.`, `Tim sa vratil na zakladnu so zachranenymi ludmi.`, `Vyprava bola prerusena.`, `Tim je uplne vycerpany.`, `Tim nemoze pokracovat: vozidlo nejde (porucha alebo palivo) a tim nevladze ist pesky.`, `Vyprava trvala prilis dlho (casovy limit).`
- riadky musia začínať `Vysledok: ` a `Dovod: ` (hľadá ich bot aj ručné scenáre)
- zachránení: počet, z koľkých na mape a percentá; ak je na mape 0 ľudí, percentá sú 0 (žiadne delenie nulou)
- ak tím niekoho zachránil, ale výsledok nie je úspech, vypíše sa `Tim zachranil ludi (N), ale nedostal sa s nimi na zakladnu.`
- palivo, voda, jedlo, zdravotnícky a opravárenský materiál: spotrebované (`START_… − zostatok`, R23) aj zostávajúce
- stav vozidla, sily tímu, počet krokov, náhodné udalosti, zvládnuté krízy, seed (`%u`)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/display.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Ako počítaš spotrebované palivo? Prečo netreba osobitné počítadlo?
2. Prečo funguje `reasons[gs->result]`? Čo by sa pokazilo, keby niekto zmenil poradie v `GameResult`?
3. Čo by sa stalo pri delení nulou a kedy by mohlo nastať?
4. Ktoré údaje zo zadania (povinná funkcia 11) tvoje hodnotenie vypisuje?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

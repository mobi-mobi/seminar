# Týždeň 6 – Zosuv pôdy: dialóg s hráčom

**Kto:** Ondrej · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 45 min · **AI:** Gemini

## Cieľ

Napíš dialóg, v ktorom si hráč pri zosuve vyberie možnosť, a výpis výsledku.

Pravidlá zosuvu sú v predchádzajúcej karte. Tu ide o rozhovor s hráčom. `run_random_event` (Michal) volá `handle_landslide`, keď padne zosuv.

## Čo presne napísať

Súbor: `src/event_landslide.c`

```c
/* Vypise moznosti a vrati volbu 1-3 (obist sa da vybrat iba ak je mozne). */
int ask_landslide_choice(const GameState *gs);

/* Cely zosuv pody aj s vypisom. */
void handle_landslide(GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- nadpis: `!!! Zosuv pody! Cesta pred vami je zablokovana. !!!`
- tri možnosti s cenami z konštánt: `1` obísť (6 paliva, −4 %, šanca 70 %), `2` odstrániť (2 kroky, −10 % síl, šanca 60 %), `3` vrátiť sa (4 paliva, bez vozidla pešo)
- ak sa obísť nedá (`can_detour` = 0), za možnosťou 1 je ` - NEDOSTUPNE` a pri jej výbere program vypíše prečo a pýta sa znova
- voľby sú konštanty `LANDSLIDE_DETOUR`, `LANDSLIDE_CLEAR`, `LANDSLIDE_RETREAT` z `rescue.h`
- pri neúspešnom odstránení sa tím vráti (`return_to_previous`) a vypíše sa to
- „vrátiť sa“ je posledná voľba, takže pri EOF sa hra nezasekne

## Príklad

```text
!!! Zosuv pody! Cesta pred vami je zablokovana. !!!
Co urobite?
  1 - pokusit sa prekazku obist (6 paliva, -4 % vozidla, sanca 70 %)
  2 - pokusit sa ju odstranit (2 kroky, -10 % sil, sanca 60 %)
  3 - vratit sa spat (4 paliva, bez vozidla pesky)
> 1
Prekazku ste uspesne obisli.
```
Zosuv uvidíš napr. pri `./rescue 42` so vstupom `1`, `2`, `4`.

## Testy, ktoré musia prejsť

- `tests/test_scenarios`: **scenár 9** (v hre so seedom 159 nastanú dva zosuvy, výstup musí byť pri rovnakom seede zhodný) a „Koniec hry …“
- ručne: `./rescue 42`, zadaj `1`, `2`, `4` a vyskúšaj všetky tri možnosti

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_scenarios && ./tests/test_scenarios   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- slučka `for (;;)` s `return choice;`, keď je voľba povolená
- `switch` na výsledok `ask_landslide_choice`
- podmienený text v `printf`: `cond ? "" : " - NEDOSTUPNE"`

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/event_landslide.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Vypise moznosti a vrati volbu 1-3 (obist sa da vybrat iba ak je mozne). */
int ask_landslide_choice(const GameState *gs);

/* Cely zosuv pody aj s vypisom. */
void handle_landslide(GameState *gs);

Pravidla, ktore musia funkcie splnat:
- nadpis: `!!! Zosuv pody! Cesta pred vami je zablokovana. !!!`
- tri možnosti s cenami z konštánt: `1` obísť (6 paliva, −4 %, šanca 70 %), `2` odstrániť (2 kroky, −10 % síl, šanca 60 %), `3` vrátiť sa (4 paliva, bez vozidla pešo)
- ak sa obísť nedá (`can_detour` = 0), za možnosťou 1 je ` - NEDOSTUPNE` a pri jej výbere program vypíše prečo a pýta sa znova
- voľby sú konštanty `LANDSLIDE_DETOUR`, `LANDSLIDE_CLEAR`, `LANDSLIDE_RETREAT` z `rescue.h`
- pri neúspešnom odstránení sa tím vráti (`return_to_previous`) a vypíše sa to
- „vrátiť sa“ je posledná voľba, takže pri EOF sa hra nezasekne

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/event_landslide.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Ako zabezpečíš, že hráč nevyberie obchádzku, keď nemá palivo? Nezacyklí sa to?
2. Prečo sú pravidlá a dialóg v samostatných funkciách?
3. Čo uvidí hráč pri každej z troch možností a čím sa líšia následky?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

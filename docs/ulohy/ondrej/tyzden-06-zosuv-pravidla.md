# Týždeň 6 – Zosuv pôdy: pravidlá

**Kto:** Ondrej · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1 – 1,5 h · **AI:** Gemini

## Cieľ

Napíš tri možnosti, ako tím zvládne zosuv pôdy (obísť, odstrániť, vrátiť sa), každú s inými následkami.

Zadanie: „Cesta před vámi je zablokovaná – objet / odstranit / vrátit se, každá možnost může mít jiné následky.“ Povinné funkcie 7 a 8 a akceptačné kritérium 15 („volba hráče má viditelný dopad“). `clear_obstacle` sa používa aj pri ceste zablokovanej zemetrasením. Zosuv nastane po príchode do cieľa, takže tím už je v novej lokácii (R16).

## Čo presne napísať

Súbor: `src/event_landslide.c`

```c
/* Da sa zosuv obist? (vozidlo pojazdne a ma 6 paliva) */
int can_detour(const GameState *gs);

/* Obist: 6 paliva, -4 % vozidla, 1 krok, uspech 70 %.
 * Pri neuspechu dalsich -8 % a navrat na predchadzajucu lokaciu. Vrati 1 pri uspechu. */
int landslide_detour(GameState *gs);

/* Odstranit prekazku: 2 kroky, -10 % sil, uspech 60 %. Vrati 1 pri uspechu.
 * Pouziva sa pri zosuve aj pri zablokovanej ceste. */
int clear_obstacle(GameState *gs);

/* Vratit sa: 4 paliva (1 krok), ak vozidlo nejde, tak pesky. */
void landslide_retreat(GameState *gs);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- `can_detour`: obísť sa dá iba vozidlom, ktoré môže ísť a má aspoň `DETOUR_FUEL` (6) paliva (`vehicle_can_drive`)
- **obísť:** −6 paliva, −4 % vozidla, 1 krok; úspech s 70 % (`chance(DETOUR_CHANCE)`) → tím zostáva, `stats.crises` +1, vráti 1; neúspech → ďalších −8 % vozidla a návrat na predchádzajúcu lokáciu (`return_to_previous`), vráti 0
- **odstrániť** (`clear_obstacle`): −10 % síl (`lose_strength`), 2 kroky (`game_advance_turn`), úspech 60 % → `stats.crises` +1, vráti 1; inak vráti 0. Návrat pri neúspechu rieši volajúci, lebo pri zablokovanej ceste sa tím nikam nevracia
- **vrátiť sa:** ak vozidlo môže ísť so 4 palivami → −4 paliva, 1 krok; inak pešo: −10 % síl (`WALK_STRENGTH_COST`), 2 kroky (`WALK_STEPS`). Potom `return_to_previous`
- poradie náhody je dôležité kvôli seedu: najprv sa zaplatí cena, potom `chance`

## Príklad

```text
tim v Lese (prisiel zo Zakladne), palivo 100, vozidlo 100 %
obist, uspech    -> palivo 94, vozidlo 96 %, tim v Lese, krizy +1
obist, neuspech  -> palivo 94, vozidlo 88 %, tim na Zakladni
vratit sa        -> palivo 96, tim na Zakladni
vratit sa, palivo 2 -> palivo 2, sily 90 %, tim na Zakladni
```

## Testy, ktoré musia prejsť

- `tests/test_events`: kontroly `obchadzka: …`, `neuspesna obchadzka: …`, `odstranenie prekazky: …`, `navrat vozidlom: …`, `navrat bez paliva: …`, `s 2 palivami sa zosuv obist neda`

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_events && ./tests/test_events   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- používaj hotové funkcie: `vehicle_can_drive`, `damage_vehicle`, `lose_strength`, `game_advance_turn`, `chance`, `return_to_previous`
- `if (chance(DETOUR_CHANCE)) { … return 1; }` a pod tým neúspešná vetva
- `gs->stats.crises++` zvýši počítadlo zvládnutých kríz

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/event_landslide.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Da sa zosuv obist? (vozidlo pojazdne a ma 6 paliva) */
int can_detour(const GameState *gs);

/* Obist: 6 paliva, -4 % vozidla, 1 krok, uspech 70 %.
 * Pri neuspechu dalsich -8 % a navrat na predchadzajucu lokaciu. Vrati 1 pri uspechu. */
int landslide_detour(GameState *gs);

/* Odstranit prekazku: 2 kroky, -10 % sil, uspech 60 %. Vrati 1 pri uspechu.
 * Pouziva sa pri zosuve aj pri zablokovanej ceste. */
int clear_obstacle(GameState *gs);

/* Vratit sa: 4 paliva (1 krok), ak vozidlo nejde, tak pesky. */
void landslide_retreat(GameState *gs);

Pravidla, ktore musia funkcie splnat:
- `can_detour`: obísť sa dá iba vozidlom, ktoré môže ísť a má aspoň `DETOUR_FUEL` (6) paliva (`vehicle_can_drive`)
- **obísť:** −6 paliva, −4 % vozidla, 1 krok; úspech s 70 % (`chance(DETOUR_CHANCE)`) → tím zostáva, `stats.crises` +1, vráti 1; neúspech → ďalších −8 % vozidla a návrat na predchádzajúcu lokáciu (`return_to_previous`), vráti 0
- **odstrániť** (`clear_obstacle`): −10 % síl (`lose_strength`), 2 kroky (`game_advance_turn`), úspech 60 % → `stats.crises` +1, vráti 1; inak vráti 0. Návrat pri neúspechu rieši volajúci, lebo pri zablokovanej ceste sa tím nikam nevracia
- **vrátiť sa:** ak vozidlo môže ísť so 4 palivami → −4 paliva, 1 krok; inak pešo: −10 % síl (`WALK_STRENGTH_COST`), 2 kroky (`WALK_STEPS`). Potom `return_to_previous`
- poradie náhody je dôležité kvôli seedu: najprv sa zaplatí cena, potom `chance`

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/event_landslide.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Aký je rozdiel medzi troma možnosťami? Kedy by si ako hráč zvolil ktorú?
2. Prečo sa obísť dá iba s pojazdným vozidlom a prečo sa vrátiť dá vždy?
3. Prečo `clear_obstacle` pri neúspechu tím nevracia, hoci pri zosuve sa tím vráti?
4. Čo sa počíta ako zvládnutá krízová situácia? (R18)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

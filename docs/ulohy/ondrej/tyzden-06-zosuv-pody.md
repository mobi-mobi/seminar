# Týždeň 6 – Zosuv pôdy

**Kto:** Ondrej · **Kedy:** 7. 12. – 13. 12. · **Odhad:** 1,5 h · **AI:** Gemini

## Cieľ

Napíš udalosť zosuvu pôdy, pri ktorej si hráč vyberie z troch možností s rôznymi následkami.

Zadanie: „Cesta před vámi je zablokovaná – objet / odstranit / vrátit se, každá možnost může mít jiné následky.“ Povinné funkcie 7 a 8, akceptačné kritérium 15. Zosuv nastane po príchode na nové miesto (R16), `gs->previous` je miesto, odkiaľ tím prišiel.

## Čo presne spraviť

Súbor: `src/events.c`

```c
/* Ondrej: hrac voli obist / odstranit / vratit sa. */
void landslide(GameState *gs);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- nadpis `!!! Zosuv pody! Cesta pred vami je zablokovana. !!!` a tri možnosti s cenami z konštánt, voľba cez `get_user_choice(1, 3)`
- **1 obísť:** iba ak `vehicle_can_drive(&gs->vehicle, DETOUR_FUEL)`, inak vypíš prečo a pýtaj sa znova. −6 paliva, −4 % vozidla, 1 krok (`advance_turn`). Úspech 70 % (`chance(DETOUR_CHANCE)`) → tím zostáva, `gs->crises++`. Neúspech → ďalších −8 % vozidla a návrat
- **2 odstrániť:** −10 % síl, 2 kroky. Úspech 60 % → tím zostáva, `gs->crises++`. Neúspech → návrat
- **3 vrátiť sa:** ak vozidlo ide so 4 palivami → −4 paliva, 1 krok; inak pešo: −10 % síl (`WALK_STRENGTH`), 2 kroky (`WALK_STEPS`)
- návrat = `gs->current = gs->previous;` a výpis, kam sa tím vrátil
- stav vozidla a sily nikdy pod 0 (`clamp`); najprv sa zaplatí cena, potom `chance` (kvôli seedu)

## Príklad

```text
tim v Lese (prisiel zo Zakladne), palivo 100
volba 3              -> palivo 96, tim na Zakladni
palivo 3, volba 1    -> Obist sa neda ... (pyta sa znova), volba 3 -> pesky, sily 90 %
volba 2              -> sily 90 %, 2 kroky, tim v Lese alebo na Zakladni
```

## Testy

- `tests/test_events`: kontroly `zosuv, …`

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_events && ./tests/test_events
```

## Nápoveda: čo sa v C hodí

- hotové funkcie: `vehicle_can_drive`, `advance_turn`, `chance`, `clamp`, `get_user_choice`
- `while (choice == 1 && !vehicle_can_drive(…))` sa pýta znova; pri konci vstupu príde 3, takže sa nezacyklí
- pri úspechu `return;` hneď skončí funkciu, návrat potom stačí napísať raz na konci

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/events.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Ondrej: hrac voli obist / odstranit / vratit sa. */
void landslide(GameState *gs);

Pravidla:
- nadpis `!!! Zosuv pody! Cesta pred vami je zablokovana. !!!` a tri možnosti s cenami z konštánt, voľba cez `get_user_choice(1, 3)`
- **1 obísť:** iba ak `vehicle_can_drive(&gs->vehicle, DETOUR_FUEL)`, inak vypíš prečo a pýtaj sa znova. −6 paliva, −4 % vozidla, 1 krok (`advance_turn`). Úspech 70 % (`chance(DETOUR_CHANCE)`) → tím zostáva, `gs->crises++`. Neúspech → ďalších −8 % vozidla a návrat
- **2 odstrániť:** −10 % síl, 2 kroky. Úspech 60 % → tím zostáva, `gs->crises++`. Neúspech → návrat
- **3 vrátiť sa:** ak vozidlo ide so 4 palivami → −4 paliva, 1 krok; inak pešo: −10 % síl (`WALK_STRENGTH`), 2 kroky (`WALK_STEPS`)
- návrat = `gs->current = gs->previous;` a výpis, kam sa tím vrátil
- stav vozidla a sily nikdy pod 0 (`clamp`); najprv sa zaplatí cena, potom `chance` (kvôli seedu)

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/events.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Aký je rozdiel medzi troma možnosťami? Kedy by si ako hráč zvolil ktorú?
2. Prečo sa obísť dá iba vozidlom, ale vrátiť sa dá vždy?
3. Ako zabezpečíš, že sa slučka pri nedostupnej obchádzke nezacyklí?
4. Čo sa počíta ako zvládnutá krízová situácia? (R18)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

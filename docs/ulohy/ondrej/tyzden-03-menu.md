# Týždeň 3 – Hlavné menu a zablokovaná cesta

**Kto:** Ondrej · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 45 min · **AI:** Gemini

## Cieľ

Napíš hlavné menu hry a menu pri zablokovanej ceste, ktoré vrátia voľbu hráča.

Hlavné menu sa zobrazí v každom ťahu (herná slučka v `main.c` ho volá). Menu zablokovanej cesty sa ukáže, keď hráč zvolí smer, ktorý zablokovalo zemetrasenie.

## Čo presne napísať

Súbor: `src/menu.c`

```c
/* Vypise hlavne menu. */
void print_main_menu(void);

/* Vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);

/* Cesta je zablokovana: 1 = pokusit sa odstranit prekazku, 2 = spat do menu. */
int menu_blocked(void);
```

Telo každej funkcie píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- hlavné menu: `1` sever, `2` juh, `3` východ, `4` západ, `5` opraviť vozidlo, `6` prerušiť výpravu
- voľby sú konštanty `MENU_NORTH` … `MENU_ABORT` z `menu.h`; čísla sa nepíšu priamo
- `menu_main` vypíše menu (cez `print_main_menu`) a vráti `get_user_choice(MENU_NORTH, MENU_ABORT)`
- `menu_blocked` vypíše `Cesta pred vami je zablokovana.` a dve možnosti: `1` pokúsiť sa prekážku odstrániť (2 kroky, −10 % síl, šanca 60 %, z konštánt `CLEAR_STEPS`, `CLEAR_STRENGTH`, `CLEAR_CHANCE`), `2` vrátiť sa do menu
- posledná voľba (`6`, resp. `2`) musí byť bezpečná, lebo pri EOF ju `get_user_choice` vráti (R8)
- výpisy bez diakritiky

## Príklad

```text
Co urobite?
  1 - ist na sever
  2 - ist na juh
  3 - ist na vychod
  4 - ist na zapad
  5 - opravit vozidlo
  6 - prerusit vypravu
> 
```

## Testy, ktoré musia prejsť

- `tests/test_scenarios`: **scenár 1**, **scenár 11** (spúšťajú celú hru a menu musí fungovať) a všetky „Koniec hry …“
- ručne: `make && ./rescue 42` a zahraj si pár ťahov

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_scenarios && ./tests/test_scenarios   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `printf` s `%d` na vypísanie konštánt v texte menu, `%%` vypíše znak `%`
- funkcia môže vrátiť výsledok inej funkcie: `return get_user_choice(…);`

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Moja uloha je naprogramovat funkcie v subore src/menu.c. Hlavicky funkcii a datove struktury su dane a nesmiem ich menit.

Funkcie:
/* Vypise hlavne menu. */
void print_main_menu(void);

/* Vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);

/* Cesta je zablokovana: 1 = pokusit sa odstranit prekazku, 2 = spat do menu. */
int menu_blocked(void);

Pravidla, ktore musia funkcie splnat:
- hlavné menu: `1` sever, `2` juh, `3` východ, `4` západ, `5` opraviť vozidlo, `6` prerušiť výpravu
- voľby sú konštanty `MENU_NORTH` … `MENU_ABORT` z `menu.h`; čísla sa nepíšu priamo
- `menu_main` vypíše menu (cez `print_main_menu`) a vráti `get_user_choice(MENU_NORTH, MENU_ABORT)`
- `menu_blocked` vypíše `Cesta pred vami je zablokovana.` a dve možnosti: `1` pokúsiť sa prekážku odstrániť (2 kroky, −10 % síl, šanca 60 %, z konštánt `CLEAR_STEPS`, `CLEAR_STRENGTH`, `CLEAR_CHANCE`), `2` vrátiť sa do menu
- posledná voľba (`6`, resp. `2`) musí byť bezpečná, lebo pri EOF ju `get_user_choice` vráti (R8)
- výpisy bez diakritiky

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne, vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke a citatelne funkcie, kazde cislo z pravidiel iba cez konstantu z rescue.h. Nahodne cisla iba cez rand_range() a chance().

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli, ako by si postupoval, a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli mi kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ktore by mi mohol polozit ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/menu.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo je posledná možnosť menu „prerušiť“ alebo „späť“? Čo to má spoločné s koncom vstupu?
2. Prečo sa v kóde píše `MENU_ABORT` a nie `6`?
3. Kde sa kontroluje, že hráč zadal číslo 1 až 6, v menu alebo v `get_user_choice`?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

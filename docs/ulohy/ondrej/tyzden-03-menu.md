# Týždeň 3 – Hlavné menu

**Kto:** Ondrej · **Kedy:** 16. 11. – 22. 11. · **Odhad:** 30 min + hranie · **AI:** Gemini

## Cieľ

Napíš hlavné menu hry, ktoré vypíše možnosti a vráti voľbu hráča.

Menu sa zobrazí v každom ťahu (volá ho herná slučka v `main.c`). Úloha je krátka. Zvyšok času si zahraj hru (`make && ./rescue 42`) a zapíš do denníka, čo ti pri hraní prekážalo.

## Čo presne spraviť

Súbor: `src/display.c`

```c
/* Ondrej: vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);
```

Telo píš medzi značky `/* @BEGIN */` a `/* @END */`. Hlavičku funkcie ani značky nemeň.

## Pravidlá

- nadpis `Co urobite?` a možnosti `1` sever, `2` juh, `3` východ, `4` západ, `5` opraviť vozidlo, `6` prerušiť výpravu
- vráti `get_user_choice(1, 6)`
- posledná voľba (`6`) musí byť bezpečná, lebo pri konci vstupu ju `get_user_choice` vráti (R8)
- bez diakritiky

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

## Testy

- ručne: `make && ./rescue 42`, skús aj písmená a prázdny riadok (scenár 11)

```sh
make test        # vsetky testy (spustaj z korena projektu)
make rescue && ./rescue
```

## Nápoveda: čo sa v C hodí

- funkcia môže vrátiť výsledok inej funkcie: `return get_user_choice(1, 6);`

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som zaciatocnik v jazyku C (C99) a robim timovy skolsky projekt "Zachranna vyprava po katastrofe" - textovu hru v konzole. Mam naprogramovat funkcie v subore src/display.c. Hlavicky funkcii a struktury su dane a nesmiem ich menit.

Funkcie:
/* Ondrej: vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);

Pravidla:
- nadpis `Co urobite?` a možnosti `1` sever, `2` juh, `3` východ, `4` západ, `5` opraviť vozidlo, `6` prerušiť výpravu
- vráti `get_user_choice(1, 6)`
- posledná voľba (`6`) musí byť bezpečná, lebo pri konci vstupu ju `get_user_choice` vráti (R8)
- bez diakritiky

Obmedzenia projektu: iba C99 a standardna kniznica, ziadne globalne premenne (stav hry je v strukture GameState, funkcie dostavaju ukazovatel GameState *gs), vypisy bez diakritiky, komentare po slovensky bez diakritiky, kratke citatelne funkcie, cisla z pravidiel iba cez konstanty z rescue.h, nahoda iba cez rand_range() a chance(), vstup od hraca iba cez get_user_choice(min, max).

Prosim, nepis mi hned cele riesenie. Najprv mi vysvetli postup a daj mi otazky, aby som na riesenie prisiel sam. Ked kod napisem, skontroluj ho, najdi chyby a vysvetli kazdy riadok, ktoremu nerozumiem. Na konci mi poloz 3 otazky, ake by mi mohol dat ucitel pri obhajobe, a skontroluj moje odpovede.

Obsah suborov src/rescue.h a src/display.h:
<sem vloz obsah suborov>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo je posledná možnosť „prerušiť“? Čo to má spoločné s koncom vstupu?
2. Kde sa kontroluje, že hráč zadal 1 až 6: v menu alebo v `get_user_choice`?
3. Čo urobí `main.c` s voľbou 1 až 4? (pozri `play_turn`)

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

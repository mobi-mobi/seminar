# Týždeň 7 – Scenáre zo zadania

**Kto:** Matej · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1,5 – 2 h · **AI:** Claude

## Cieľ

Prejdi všetkých 13 scenárov zo zadania a výsledky zapíš do `docs/testy.md`.

Plán, týždeň 7: „prejsť všetkých 13 scenárov zo zadania a zapísať výsledky do docs/testy.md“. Väčšinu pokrývajú automatické testy, scenáre 1, 9, 11, 12 a 13 sa prejdú ručne so seedom a pripraveným vstupom.

## Čo presne spraviť

1. `make test`: všetky automatické testy musia prejsť.
2. Ručné scenáre z tabuľky v `docs/testy.md`, napríklad:

```sh
./rescue 42  < tests/inputs/scenar_01.txt
./rescue 199 < tests/inputs/scenar_09.txt > a.txt
./rescue 199 < tests/inputs/scenar_09.txt > b.txt
cmp a.txt b.txt && echo rovnake
./rescue 42  < tests/inputs/scenar_11.txt
./rescue 262 < tests/inputs/scenar_12.txt
./rescue 135 < tests/inputs/scenar_13.txt
```

3. Do stĺpca „Stav“ v `docs/testy.md` zapíš OK alebo opíš chybu.
4. Nájdené chyby nahlás autorovi funkcie (podľa značky `@TASK`).

## Pravidlá

- každý scenár má v `docs/testy.md` postup, očakávaný výsledok a stav
- pri chybe zapíš seed a vstup, aby sa dala zopakovať

## Príklad

```text
| 12 | Zachrana a navrat | ./rescue 262 < tests/inputs/scenar_12.txt | Vysledok: USPECH | rucne | OK |
```

## Testy

- `make test` a ručné scenáre

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_events && ./tests/test_events
```

## Nápoveda: čo sa v C hodí

- `cmp` porovná dva súbory; na Windows `fc a.txt b.txt`

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Som tester v timovom projekte v C (textova hra "Zachranna vyprava po katastrofe"). Mam 13 testovacich scenarov zo zadania a tabulku v docs/testy.md. Pomoz mi pre kazdy scenar vymysliet, co presne mam vo vystupe programu skontrolovat, a ako zapisat vysledok tak, aby ho ucitel pochopil. Nepis kod.

<sem vloz docs/zadanie.md (cast Testovaci scenare) a docs/testy.md>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo niektoré scenáre testuješ automaticky a niektoré ručne?
2. Ako overíš, že rovnaký seed dá rovnaký priebeh (scenár 9)?
3. Ktoré akceptačné kritériá zo zadania tvoje testy pokrývajú?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/matej.md` (čo som spravil, ako som použil AI, problémy)

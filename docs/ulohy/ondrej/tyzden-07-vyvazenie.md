# Týždeň 7 – Vyváženie hry (s Kryštofom)

**Kto:** Ondrej · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1 – 2 h · **AI:** Gemini

## Cieľ

Spolu s Kryštofom navrhnite úpravu čísel alebo pravidiel, aby hra nebola príliš ľahká ani ťažká.

Plán, týždeň 7. Bot zistil, že rozumný hráč vyhrá v 99 % hier za ~5 krokov (`docs/vyvazenie.md`). Ondrej skúša palivo a udalosti, Kryštof zásoby.

## Čo presne spraviť

Žiadna nová funkcia. Konštanty v `src/rescue.h` meníte iba po dohode s Michalom.

1. `make && python3 tools/bot.py --seeds 300`: zapíšte si východiskové čísla.
2. Prečítajte `docs/vyvazenie.md`, časť „Návrhy“.
3. Zmeňte jednu konštantu (`EVENT_CHANCE`, `START_FUEL`, `FUEL_…`), pustite bota, porovnajte.
4. Výsledky zapíšte do `docs/vyvazenie.md` a návrh prineste na nedeľné stretnutie.

## Pravidlá

- naraz meniť iba jednu konštantu
- po zmene musí `make test` prejsť
- zmena pravidiel (nie čísel) je rozšírenie, schvaľuje ju celý tím

## Príklad

```text
rozumna strategia: vyhry 99 %, dlzka 4.6 kroku
EVENT_CHANCE 30 -> 40: vyhry ?, dlzka ?
```

## Testy

- `make test` musí prejsť aj po zmene

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- konštanty sú pomenované v `src/rescue.h`, netreba hľadať čísla v kóde

## Prompt pre AI

Skopíruj do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Robime timovy skolsky projekt v C: textova hra "Zachranna vyprava po katastrofe". Bot odohral 1000 hier, vysledky su v docs/vyvazenie.md, konstanty v src/rescue.h. Pomoz nam pochopit, preco je hra prilis lahka, a navrhni 2 az 3 zmeny konstant. Ku kazdej vysvetli, co ocakavas a ako to overime botom. Nepis kod.

<sem vloz docs/vyvazenie.md a src/rescue.h>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo je hra pri pôvodných číslach príliš ľahká? Ukážte to na číslach z bota.
2. Ktorú konštantu ste zmenili a ako sa zmenili výsledky?
3. Prečo meniť iba jednu vec naraz?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, problémy)

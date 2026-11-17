# Týždeň 7 – Vyváženie hry (s Kryštofom)

**Kto:** Ondrej · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1 – 2 h · **AI:** Gemini

## Cieľ

Spolu s Kryštofom navrhnite úpravu čísel alebo pravidiel tak, aby hra nebola príliš ľahká ani ťažká.

Plán, týždeň 7: „upraviť čísla (zásoby, spotreba), aby hra nebola príliš ľahká ani ťažká“. Bot zistil, že rozumný hráč vyhrá v 98,8 % hier za ~5 krokov (`docs/vyvazenie.md`).

## Čo presne napísať

Žiadna nová funkcia. Meníte iba konštanty v `src/rescue.h`, a to až po dohode s Michalom, lebo `rescue.h` je spoločný súbor.

1. `make && python3 tools/bot.py --seeds 300`: zapíšte si východiskové čísla.
2. Prečítajte `docs/vyvazenie.md`, časť „Návrhy na úpravu“.
3. Vyskúšajte jednu zmenu konštanty, znova pustite bota a porovnajte.
4. Výsledky zapíšte do `docs/vyvazenie.md` (tabuľka pred/po) a návrh prineste na nedeľné stretnutie.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- naraz meniť iba jednu konštantu, inak neviete, čo spôsobilo zmenu
- po zmene musí `make test` stále prejsť (testy môžu potrebovať upraviť očakávané čísla; to rieši Matej)
- zmeny pravidiel (nie iba čísel) sú rozšírenie a schvaľuje ich celý tím

## Príklad

```text
strategia rozumna: vyhry 98.8 %, priemerna dlzka 4.8 kroku
zmena EVENT_CHANCE 30 -> 40: vyhry ?, priemerna dlzka ?
```

## Testy, ktoré musia prejsť

- `make test` musí prejsť aj po zmene

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_scenarios && ./tests/test_scenarios   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- konštanty sú v `src/rescue.h` a sú pomenované, netreba hľadať čísla v kóde

## Prompt pre AI

Skopíruj celý text do Gemini a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Robime timovy skolsky projekt v C: textova hra "Zachranna vyprava po katastrofe". Bot odohral 1000 hier a vysledky su v priloženom subore docs/vyvazenie.md, konstanty hry su v src/rescue.h. Pomoz nam pochopit, preco je hra prilis lahka, a navrhni 2 az 3 zmeny konstant. Ku kazdej vysvetli, co ocakavas, ze sa zmeni, a ako to overime botom. Nepis kod, iba vysvetluj.

<sem vloz docs/vyvazenie.md a src/rescue.h>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo je hra pri pôvodných číslach príliš ľahká? Ukážte to na číslach z bota.
2. Ktorú konštantu ste zmenili, prečo a ako sa zmenili výsledky?
3. Prečo je dobré meniť iba jednu vec naraz?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/ondrej.md` (čo som spravil, ako som použil AI, aké problémy nastali)

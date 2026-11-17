# Týždeň 7 – Vyváženie hry (s Ondrejom)

**Kto:** Kryštof · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1 – 2 h · **AI:** Claude

## Cieľ

Spolu s Ondrejom navrhnite úpravu čísel alebo pravidiel tak, aby hra nebola príliš ľahká ani ťažká.

Rovnaká úloha ako `docs/ulohy/ondrej/tyzden-07-vyvazenie.md`, robíte ju spolu. Kryštof sa zameria na zásoby (voda, jedlo), Ondrej na palivo a udalosti.

## Čo presne napísať

Pozri kartu `docs/ulohy/ondrej/tyzden-07-vyvazenie.md`. Ty skúšaš zmeny `START_WATER`, `START_FOOD`, `FOOD_EVERY_STEPS` a `HUNGER_STRENGTH_LOSS`.

## Pravidlá (zo zadania a z `docs/rozhodnutia.md`)

- naraz meniť iba jednu konštantu
- po zmene musí `make test` prejsť

## Príklad

```text
START_WATER 20 -> 30: priemerna dlzka hry ?, podiel zachranenych ?
```

## Testy, ktoré musia prejsť

- `make test` musí prejsť aj po zmene

Spustenie (z koreňa projektu):

```sh
make test                        # vsetky testy
make tests/test_supplies && ./tests/test_supplies   # iba tvoj test
```

## Nápoveda: čo sa v C hodí

- `python3 tools/bot.py --seeds 300` je rýchlejší ako 1000 seedov

## Prompt pre AI

Skopíruj celý text do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Robime timovy skolsky projekt v C: textova hra "Zachranna vyprava po katastrofe". Hra trva najviac okolo 25 krokov, lebo sa minie voda (vysledky bota su v docs/vyvazenie.md). Vysvetli mi, ako START_WATER, START_FOOD, FOOD_EVERY_STEPS a HUNGER_STRENGTH_LOSS spolu urcuju dlzku hry, a navrhni, ako to overit botom. Nepis kod.

<sem vloz docs/vyvazenie.md a src/rescue.h>
```

## Otázky na obhajobu

Na tieto otázky máš vedieť odpovedať vlastnými slovami bez pozerania do kódu:

1. Prečo hra trvá najviac ~25 krokov? Vypočítaj to z konštánt.
2. Ktorú konštantu ste zmenili a ako sa zmenili výsledky bota?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, aké problémy nastali)

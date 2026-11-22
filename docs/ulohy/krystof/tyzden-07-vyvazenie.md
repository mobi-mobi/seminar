# Týždeň 7 – Vyváženie hry (s Ondrejom)

**Kto:** Kryštof · **Kedy:** 14. 12. – 20. 12. · **Odhad:** 1 – 2 h · **AI:** Claude

## Cieľ

Spolu s Ondrejom navrhnite úpravu čísel, aby hra nebola príliš ľahká ani ťažká.

Rovnaká úloha ako `docs/ulohy/ondrej/tyzden-07-vyvazenie.md`. Ty skúšaš zásoby: `START_WATER`, `START_FOOD`, `HUNGER_STRENGTH`.

## Čo presne spraviť

Postup je v Ondrejovej karte. Spustite bota (`python3 tools/bot.py --seeds 300`), zmeňte jednu konštantu, porovnajte a zapíšte do `docs/vyvazenie.md`.

## Pravidlá

- naraz iba jedna konštanta
- po zmene musí `make test` prejsť

## Príklad

```text
START_WATER 20 -> 30: dlzka hry ?, podiel zachranenych ?
```

## Testy

- `make test` musí prejsť aj po zmene

```sh
make test        # vsetky testy (spustaj z korena projektu)
make tests/test_team && ./tests/test_team
```

## Nápoveda: čo sa v C hodí

- 300 seedov je rýchlejších ako 1000

## Prompt pre AI

Skopíruj do Claude a na koniec vlož obsah súborov, ktoré sú v ňom uvedené.

```text
Robime timovy skolsky projekt v C: textova hra "Zachranna vyprava po katastrofe". Hra trva najviac okolo 25 krokov, lebo sa minie voda (docs/vyvazenie.md). Vysvetli mi, ako START_WATER, START_FOOD a HUNGER_STRENGTH spolu urcuju dlzku hry, a navrhni, ako to overit botom. Nepis kod.

<sem vloz docs/vyvazenie.md a src/rescue.h>
```

## Otázky na obhajobu

Odpovedz vlastnými slovami, bez pozerania do kódu:

1. Prečo hra trvá najviac ~25 krokov? Vypočítaj to z konštánt.
2. Ktorú konštantu ste zmenili a čo to spravilo?

## Keď skončíš

- [ ] `make` prejde bez varovaní
- [ ] testy z tejto karty prechádzajú
- [ ] commit zo svojho účtu vo svojej vetve, pull request na `main`
- [ ] zápis do denníka `docs/dennik/krystof.md` (čo som spravil, ako som použil AI, problémy)

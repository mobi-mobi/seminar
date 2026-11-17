# Vyváženie hry

Merané nástrojom `tools/bot.py` (po `make`: `python3 tools/bot.py`) na seedoch 1 – 1000, 17. 11. 2026. Bot hrá skutočnú hru cez menu a konštanty nemení.

> Pôvodne bol plánovaný bot v C (`tools/bot.c`). V rozsahu v1 bol odložený (R1). Namiesto neho vznikol krátky bot v Pythone, ktorý ovláda hotovú hru cez vstup a výstup, takže hru nemusí nijako meniť (R14).

## Stratégie

- **náhodná:** v každom menu volí náhodne, výpravu sama neprerušuje,
- **rozumná:** pomáha preživším, opravuje, obchádza zosuvy, po prvej záchrane sa najkratšou známou cestou vracia na základňu,
- **dôkladná:** ako rozumná, ale objavuje celú mapu a vracia sa, až keď je všetko prejdené alebo zostáva 7 vody a menej.

## Výsledky

| | náhodná | rozumná | dôkladná |
|---|---|---|---|
| výhry | 62,6 % | 98,8 % | 93,4 % |
| priemerná dĺžka hry | 12,0 kroku | 4,8 kroku | 12,7 kroku |
| priemerne zachránených | 2,97 (27 % ľudí na mape) | 2,53 (25 %) | 5,72 (53 %) |
| priemerne náhodných udalostí | 1,24 | 0,51 | 1,45 |

**Dôvody prehry:**

| dôvod | náhodná | rozumná | dôkladná |
|---|---|---|---|
| vyčerpaný tím | 189 | 12 | 57 |
| prerušenie (pri poruche motora zvolí „prerušiť“) | 145 | 0 | 0 |
| došlo palivo | 20 | 0 | 6 |
| došlo palivo v nebezpečnej zóne | 7 | 0 | 3 |
| uviaznutie | 13 | 0 | 0 |

Ďalšie zistenia z náhodného hľadania (~50 000 hier pri hľadaní vstupov do testov):

- **Najdlhšia hra mala 26 krokov.** Voda (20) sa minie po 20 krokoch, potom tím stráca 20 % síl za krok. **Časový limit 200 krokov sa preto nedá dosiahnuť.**
- **Najnižší stav vozidla bol 7 %.** Zničené vozidlo sa v náhodných hrách neobjavilo. Opotrebenie je 1 – 7 % za presun a zemetrasenie ubúda 8 – 20 %, ale presunov je na to príliš málo.

## Čo z toho vyplýva

1. **Výhra je príliš ľahká.** Na výhru stačí zachrániť jedného človeka a vrátiť sa. Rozumný hráč vyhrá takmer vždy za 4 – 5 krokov a hru „neodohrá“.
2. **Príchod na základňu hru vždy ukončí.** Ak je zachránený aspoň jeden človek, výprava končí pri každom prechode cez základňu. Aj dôkladná stratégia sa tak často zastaví skôr, než prejde celú mapu.
3. **Hlavný obmedzujúci zdroj je voda, nie palivo.** Hra trvá najviac ~25 krokov a palivo (100) vystačí na ~12 presunov, takže obe sa míňajú podobne rýchlo. Jedlo (10, každý druhý krok) sa minie v rovnakom čase ako voda (krok 20).
4. Zničené vozidlo a časový limit sú v súčasnom nastavení iba poistky. Overujú ich unit testy.

## Návrhy na úpravu (týždeň 7, Kryštof a Ondrej)

Nič z toho nie je zapracované. Rozhodnutie je na tíme.

| Návrh | Zmena | Dopad |
|---|---|---|
| A | Výsledok hodnotiť aj podľa podielu zachránených, napr. „úspech“ pri ≥ 50 %, „čiastočný úspech“ pri menej | výhra prestane byť triviálna, zachová sa pravidlo zo zadania („zachráni aspoň časť ľudí“) |
| B | Návrat na základňu ako voľba hráča (rozšírenie 1): na základni sa doplnia zásoby a hráč sa rozhodne, či končí | hráč môže spraviť viac výprav, úspech nebude automatický |
| C | `START_WATER 30` alebo `WATER_PER_STEP` iba pri presune | dlhšie hry, viac priestoru na rozhodovanie |
| D | `EVENT_CHANCE 40` | viac udalostí a zvládnutých kríz (dnes 0,5 – 1,5 na hru) |
| E | `MAX_STEPS 40` | časový limit by sa stal dosiahnuteľnou podmienkou |

Odporúčanie: najmenší zásah s najväčším účinkom je **A**, potom **B**.

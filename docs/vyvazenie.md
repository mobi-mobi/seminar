# Vyváženie hry

Merané nástrojom `tools/bot.py` (po `make`: `python3 tools/bot.py`) na seedoch 1 – 1000, verzia 2 (22. 11. 2026). Bot hrá skutočnú hru cez menu a konštanty nemení (R14).

## Stratégie

- **náhodná:** v každom menu volí náhodne, výpravu sama neprerušuje,
- **rozumná:** pomáha preživším, opravuje, obchádza zosuvy, po prvej záchrane sa najkratšou známou cestou vracia na základňu,
- **dôkladná:** ako rozumná, ale objavuje celú mapu a vracia sa, až keď je všetko prejdené alebo zostáva 7 vody a menej.

## Výsledky

| | náhodná | rozumná | dôkladná |
|---|---|---|---|
| výhry | 64,0 % | 99,4 % | 97,2 % |
| priemerná dĺžka hry | 12,1 kroku | 4,6 kroku | 12,6 kroku |
| priemerne zachránených | 3,13 (29 % ľudí na mape) | 2,48 (25 %) | 5,68 (53 %) |
| priemerne náhodných udalostí | 1,22 | 0,47 | 1,44 |

**Dôvody prehry:**

| dôvod | náhodná | rozumná | dôkladná |
|---|---|---|---|
| vyčerpaný tím | 179 | 3 | 21 |
| prerušenie (pri poruche motora zvolí „prerušiť“) | 143 | 0 | 0 |
| tím nemôže pokračovať (palivo, porucha, bez síl) | 38 | 3 | 7 |

Najdlhšia hra pri náhodnom hraní mala ~26 krokov, takže časový limit 200 krokov sa nedá dosiahnuť (R11).

## Čo z toho vyplýva

1. **Výhra je príliš ľahká.** Stačí zachrániť jedného človeka a vrátiť sa. Rozumný hráč vyhrá takmer vždy za 4 – 5 krokov.
2. **Príchod na základňu hru vždy ukončí.** Aj dôkladná stratégia sa často zastaví skôr, než prejde celú mapu, lebo cestou prejde cez základňu.
3. **Hlavný obmedzujúci zdroj je voda.** Voda (20) a jedlo (10, každý druhý krok) sa minú v 20. kroku, potom tím stráca 20 % síl za krok.
4. Zemetrasenie nikdy neodreže miesto (R21), preto takmer všetky prehry spôsobia zásoby alebo zlé rozhodnutia.

## Návrhy na úpravu (týždeň 7, Kryštof a Ondrej)

Nič z toho nie je zapracované, rozhodne tím.

| Návrh | Zmena | Dopad |
|---|---|---|
| A | Výsledok hodnotiť aj podľa podielu zachránených, napr. „úspech“ pri ≥ 50 %, „čiastočný úspech“ pri menej | výhra prestane byť triviálna, zostane pravidlo zo zadania („zachráni aspoň časť ľudí“) |
| B | Návrat na základňu ako voľba hráča (rozšírenie 1), na základni sa doplnia zásoby | viac výprav, úspech nebude automatický |
| C | `START_WATER 30` | dlhšie hry, viac rozhodovania |
| D | `EVENT_CHANCE 40` | viac udalostí a zvládnutých kríz |
| E | `MAX_STEPS 40` | časový limit by sa stal dosiahnuteľným |

Odporúčanie: najmenší zásah s najväčším účinkom je **A**, potom **B**.

# Záchranná výprava po katastrofe

Textová simulácia v jazyku C. Seminárna práca z programovania, tím: **Michal** (vedúci), **Kryštof**, **Ondrej**, **Matej**.

Po silnom zemetrasení vedieš záchranný tím s terénnym vozidlom do postihnutej oblasti. Hľadáš preživších, hospodáriš s palivom, vodou, jedlom, zdravotníckym a opravárenským materiálom a snažíš sa vrátiť na základňu. Svet sa mení podľa tvojich rozhodnutí a náhodných udalostí.

## Ako sa hrá

Na začiatku program vygeneruje oblasť: 6 až 10 miest na mriežke 5 × 5, základňa je v strede. Po každom kroku vidíš stav tímu, aktuálne miesto a dostupné smery (zablokované sú označené).

| Voľba | Akcia |
|---|---|
| 1 – 4 | ísť na sever, juh, východ, západ |
| 5 | opraviť vozidlo |
| 6 | prerušiť výpravu |

Počas hry sa rozhoduješ aj v situáciách: preživší (pomôcť / pokračovať), zosuv pôdy (obísť / odstrániť / vrátiť sa) a porucha motora (opraviť / pešo / prerušiť). Po každej voľbe sa obrazovka vymaže a ukáže výsledok a nový stav.

**Cieľ:** zachrániť aspoň jedného človeka a vrátiť sa na základňu.

## Pravidlá a čísla

Všetky čísla sú pomenované konštanty v `src/rescue.h`.

**Začiatok:** palivo 100, voda 20, jedlo 10, zdravotnícky materiál 15, opravárenský materiál 10, vozidlo 100 %, sily tímu 100 %.

**Presun vozidlom** (podľa cieľa):

| Terén | Palivo | Opotrebenie |
|---|---|---|
| základňa, cesta | 5 | 1 % |
| dedina | 6 | 1 % |
| les | 8 | 2 % |
| rieka | 9 | 3 % |
| hory | 12 | 4 % |

- Poškodené miesto: +2 paliva a +1 %. Nebezpečné miesto: +4 paliva a +2 %. K opotrebeniu sa pridáva náhodných 0 – 1 %.
- Nebezpečenstvo na mieste: požiar −5 % síl pri príchode, poškodená cesta +1 % opotrebenia, zosuv +2 paliva.
- **Pešo** (vozidlo je pokazené, na 0 % alebo nemá palivo): 0 paliva, −10 % síl, presun trvá 2 kroky.
- **Oprava:** 3 opravárenského materiálu, +20 % (najviac 100 %). Pokazený motor sa podarí opraviť so 75 % pravdepodobnosťou, materiál sa minie aj pri neúspechu.

**Kroky:** každý krok −1 voda, každý druhý krok −1 jedlo. Bez vody alebo jedla tím stráca 20 % síl za krok. Pri zásobe 5 a menej program upozorní.

**Preživší:** zdraví sa zachránia vždy, každý zranený stojí 2 zdravotníckeho materiálu. Keď materiál nestačí, zachráni sa časť.

**Náhodné udalosti** (30 % po presune mimo základne, potom dva presuny bez udalosti):

| Udalosť | Váha | Efekt |
|---|---|---|
| zosuv pôdy | 40 | obísť: 6 paliva, −4 %, úspech 70 % (inak ďalších −8 % a návrat) · odstrániť: 2 kroky, −10 % síl, úspech 60 % (inak návrat) · vrátiť sa: 4 paliva (bez vozidla pešo) |
| zemetrasenie | 25 | vozidlo −8 až −20 %, zablokuje sa jedna cesta (nikdy nie tak, aby nejaké miesto zostalo odrezané), s 60 % sa zhorší jedno miesto |
| porucha motora | 35 | motor nejde (stav −5 až −15 %), na výber oprava, pešo alebo prerušenie |

Zablokovaná cesta zostáva neprejazdná do konca hry. Vozidlo, ktoré nejde (porucha, 0 % alebo málo paliva), nahradí chôdza pešo.

**Koniec:** úspech (na základni a aspoň 1 zachránený, má prednosť), alebo prerušenie, vyčerpaný tím (sily 0 %), tím nemôže pokračovať (vozidlo nejde a na chôdzu nemá sily), viac ako 200 krokov. Na konci sa vypíše hodnotenie: výsledok a dôvod, zachránení, spotrebované a zostávajúce zdroje, stav vozidla, sily, kroky, udalosti, zvládnuté krízy a seed.

## Preklad a spustenie

### Linux / macOS (gcc alebo clang)

```sh
make              # prelozi hru do ./rescue
./rescue 42       # hra so seedom 42 (rovnaky seed = rovnaka hra)
./rescue          # program sa opyta na seed, 0 = nahodny
make test         # prelozi a spusti vsetky testy (z korena projektu)
make clean
```

### Windows (MinGW, gcc)

```bat
gcc -std=c99 -Wall -Wextra -pedantic -o rescue.exe src\*.c
rescue.exe 42
```

Testy na Windows: s nainštalovaným `make` (napr. z MSYS2) stačí `make test`.

### Visual Studio

1. Nový projekt **Empty Project** (C++).
2. Pridať všetky súbory zo `src/` (*Add → Existing Item*).
3. *Vlastnosti projektu → C/C++ → Advanced → Compile As:* **Compile as C Code (/TC)**.
4. Spustiť (Ctrl+F5). Seed sa dá zadať v *Debugging → Command Arguments*.

Kód hry používa iba štandardnú knižnicu C99 a nepoužíva `strcpy`, `sprintf` ani `scanf`, takže `/W3` nemá hlásiť varovanie C4996. Obrazovka sa maže príkazom `cls`. (Na Visual Studiu to ešte nebolo vyskúšané, overí sa v týždni 7.)

## Štruktúra projektu

```
src/
  rescue.h       konstanty, enumy, struktury                     Michal + Krystof
  main.c         vstupny bod, seed, herna slucka                 Michal
  utils.c/.h     citanie vstupu, nahoda                          Ondrej
  map.c/.h       generovanie mapy, presun timu                   Michal
  display.c/.h   stav a miesto (Krystof), menu a hodnotenie (Ondrej)
  team.c/.h      palivo (Ondrej), zasoby (Krystof), oprava (Matej), koniec hry (Michal)
  survivors.c/.h zachrana prezivsich                             Krystof
  events.c/.h    vyber udalosti a zemetrasenie (Michal), zosuv (Ondrej), porucha (Krystof)
tests/           test.h (ramec), 5 testovacich programov, vstupy pre rucne scenare   Matej
tools/           make_skeleton.py (kostra pre tim), bot.py (vyvazenie)               Michal
docs/            zadanie, plan, architektura, rozhodnutia, testy, karty uloh
```

Vlastník je pri každej funkcii (značka `@TASK meno tyzden funkcia`). Podrobnosti: `docs/architektura.md`. Všetky logické rozhodnutia: `docs/rozhodnutia.md`.

## Kto čo robil

| Člen | Časti |
|---|---|
| Michal | návrh, `rescue.h` (s Kryštofom), mapa a presun, herná slučka, koniec hry, výber udalostí a zemetrasenie, nástroje, kontrola kódu |
| Kryštof | dátové štruktúry (s Michalom), výpis stavu a miesta, voda, jedlo a sily, záchrana preživších, porucha motora |
| Ondrej | čítanie vstupu a náhoda, hlavné menu, palivo a opotrebenie, záverečné hodnotenie, zosuv pôdy |
| Matej | testovací rámec a testy, oprava vozidla, 13 scenárov zo zadania |

Rozdelenie po týždňoch: `docs/plan-projektu.md` a `docs/ulohy/prehlad.md`.

## Použitie AI

Kód vznikal s pomocou AI, každý člen rozumie svojej časti a vie ju vysvetliť. Učiteľ používanie AI povolil. Ako sme AI používali, je v kartách úloh (`docs/ulohy/`) a vo vývojových denníkoch (`docs/dennik/`).
# seminar
# seminar

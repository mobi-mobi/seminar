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

Počas hry sa rozhoduješ aj v situáciách: preživší (pomôcť / pokračovať), zosuv pôdy (obísť / odstrániť / vrátiť sa), porucha motora (opraviť / pešo / prerušiť) a zablokovaná cesta (odstrániť / späť).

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
- **Pešo** (vozidlo je pokazené alebo nemá palivo): 0 paliva, −10 % síl, presun trvá 2 kroky.
- **Oprava:** 3 opravárenského materiálu, +20 % (najviac 100 %). Pokazený motor sa podarí opraviť so 75 % pravdepodobnosťou, materiál sa minie aj pri neúspechu.

**Kroky:** každý krok −1 voda, každý druhý krok −1 jedlo. Bez vody alebo jedla tím stráca 20 % síl za krok. Pri zásobe 5 a menej program upozorní.

**Preživší:** zdraví sa zachránia vždy, každý zranený stojí 2 zdravotníckeho materiálu. Keď materiál nestačí, zachráni sa časť.

**Náhodné udalosti** (30 % po presune mimo základne, potom dva presuny bez udalosti):

| Udalosť | Váha | Efekt |
|---|---|---|
| zosuv pôdy | 40 | obísť: 6 paliva, −4 %, úspech 70 % (inak ďalších −8 % a návrat) · odstrániť: 2 kroky, −10 % síl, úspech 60 % (inak návrat) · vrátiť sa: 4 paliva |
| zemetrasenie | 25 | vozidlo −8 až −20 %, jedna cesta sa zablokuje, s 60 % sa zhorší jedno miesto |
| porucha motora | 35 | motor nejde (stav −5 až −15 %), na výber oprava, pešo alebo prerušenie |

**Koniec:** úspech (na základni a aspoň 1 zachránený, má prednosť), alebo neúspech: prerušenie, zničené vozidlo, vyčerpaný tím, došlo palivo, uviaznutie, viac ako 200 krokov. Na konci sa vypíše hodnotenie: výsledok a dôvod, zachránení, spotrebované a zostávajúce zdroje, stav vozidla, sily, kroky, udalosti, zvládnuté krízy a seed.

## Preklad a spustenie

### Linux / macOS (gcc alebo clang)

```sh
make              # prelozi hru do ./rescue
./rescue 42       # hra so seedom 42 (rovnaky seed = rovnaka hra)
./rescue          # program sa opyta na seed, 0 = nahodny
make test         # prelozi a spusti vsetky testy
make clean
```

### Windows (MinGW, gcc)

```bat
gcc -std=c99 -Wall -Wextra -pedantic -o rescue.exe src\*.c
rescue.exe 42
```

Testy na Windows: s nainštalovaným `make` (napr. z MSYS2) stačí `make test`. Testy volajú `rescue.exe`.

### Visual Studio

1. Nový projekt **Empty Project** (C++).
2. Pridať všetky súbory zo `src/` (*Add → Existing Item*).
3. *Vlastnosti projektu → C/C++ → Advanced → Compile As:* **Compile as C Code (/TC)**.
4. Spustiť (Ctrl+F5). Seed sa dá zadať v *Debugging → Command Arguments*.

Kód hry používa iba štandardnú knižnicu C99 a nepoužíva `strcpy`, `sprintf` ani `scanf`, takže `/W3` nemá hlásiť varovanie C4996. (Na Visual Studiu to ešte nebolo vyskúšané, overí sa v týždni 7.)

## Štruktúra projektu

```
src/
  rescue.h            konstanty, enumy, struktury            Michal + Krystof
  main.c              vstupny bod, herna slucka               Michal
  utils.c/.h          citanie vstupu, nahoda                  Ondrej
  map.c/.h            generovanie mapy                        Michal
  display.c/.h        vypisy stavu a lokacie                  Krystof
  menu.c/.h           hlavne menu, zablokovana cesta          Ondrej
  movement.c/.h       zaciatok hry, presun                    Michal
  vehicle.c/.h        palivo a opotrebenie                    Ondrej
  supplies.c/.h       voda, jedlo, sily, kroky                Krystof
  repair.c/.h         oprava vozidla                          Matej
  survivors.c/.h      zachrana prezivsich                     Krystof
  endgame.c/.h        koniec hry                              Michal
  summary.c/.h        zaverecne hodnotenie                    Ondrej
  events.c/.h         nahodne udalosti, zemetrasenie          Michal
  event_landslide.c/.h  zosuv pody                            Ondrej
  event_engine.c/.h   porucha motora                          Krystof
tests/                testovaci ramec, testy, vstupy          Matej
tools/                kostra pre tim, bot na vyvazenie        Michal
docs/                 zadanie, plan, architektura, rozhodnutia, testy, karty uloh
```

Podrobnosti: `docs/architektura.md`. Všetky logické rozhodnutia a ich dôvody: `docs/rozhodnutia.md`.

## Kto čo robil

| Člen | Časti |
|---|---|
| Michal | návrh a architektúra, `rescue.h` (s Kryštofom), mapa, herná slučka, presun, koniec hry, udalosti a zemetrasenie, nástroje, kontrola kódu |
| Kryštof | dátové štruktúry (s Michalom), výpisy, voda, jedlo a sily, záchrana preživších, porucha motora |
| Ondrej | čítanie vstupu a náhoda, menu, palivo a opotrebenie, záverečné hodnotenie, zosuv pôdy |
| Matej | testovací rámec a testy, oprava vozidla, 13 scenárov zo zadania |

Rozdelenie po týždňoch je v `docs/plan-projektu.md` a `docs/ulohy/prehlad.md`.

## Použitie AI

Kód vznikal s pomocou AI, každý člen rozumie svojej časti a vie ju vysvetliť. Učiteľ používanie AI povolil. Ako sme AI používali, je v kartách úloh (`docs/ulohy/`) a vo vývojových denníkoch (`docs/dennik/`).

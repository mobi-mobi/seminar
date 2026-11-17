# Prompt pre Claude Code – referenčná implementácia hry „Záchranná výprava po katastrofe“

> Ako použiť: vytvor prázdny priečinok `rescue-referencia/`, nakopíruj doň `README.md`, `docs/plan-projektu.md`, osobné denníky z `docs/dennik/` a **text zadania** (ideálne ako `docs/zadanie.md` alebo PDF). Potom v tom priečinku spusti Claude Code a vlož mu všetko od čiary nižšie.

---

## Kto som a čo chcem

Som Michal, vedúci štvorčlenného tímu na seminárnej práci z programovania v C. V tíme sú ešte Kryštof, Ondrej a Matej. Sú to začiatočníci a pracujú s AI (Kryštof a Matej s Claude, Ondrej s Gemini). Učiteľ používanie AI výslovne povolil. Hodnotí najmä to, či každý vie vysvetliť logické rozhodnutia vo svojej časti, a priebežnú prácu v Gite a vo vývojových denníkoch.

Chcem od teba **kompletnú, funkčnú referenčnú implementáciu celej hry**. Bude to náš jediný zdroj pravdy o tom, ako má hra vyzerať a fungovať. Z nej potom:

1. vygenerujem **kostru** (všetky súbory, hlavičky, dátové štruktúry a moje časti hotové, ostatné funkcie ako prázdne stuby, ktoré sa dajú preložiť),
2. každý člen tímu dostane **kartu úlohy**, podľa ktorej svoju funkciu naprogramuje sám so svojou AI a commitne ju zo svojho účtu,
3. referenčné testy overia, že jeho verzia funguje rovnako ako referencia.

Referencia zostane v samostatnom priečinku (súkromnom repozitári), nie v tímovom repozitári. Do tímového repa ide iba kostra a karty úloh.

---

## Ako máš postupovať

Pracuj vo fázach. Po každej fáze over, že sa projekt preloží bez varovaní a testy prechádzajú. Až potom pokračuj. Priebežne zapisuj do `docs/log-vyvoja.md`, čo si urobil.

1. **Prečítaj podklady:** `README.md`, `docs/plan-projektu.md`, `docs/dennik/*.md` a zadanie v `docs/zadanie.*`. **Ak zadanie v priečinku nie je, zastav sa a vypýtaj si ho.** Potrebuješ z neho presné znenie povinných funkcií, akceptačných kritérií a 13 testovacích scenárov.
2. **Navrhni architektúru** podľa sekcie „Štruktúra projektu“ nižšie. Napíš `docs/architektura.md` a ukáž mi ju. Kým ju neschválim, nepíš kód.
3. **Implementuj** v poradí: `rescue.h` → `utils` → `map` → `display` → `menu` → `game` (pohyb) → `vehicle` + `supplies` → `repair` → `survivors` → `endgame` + `summary` → `events` (+ zosuv, porucha) → `main`.
4. **Testy:** jednoduchý vlastný testovací rámec, testy pre každý modul a všetkých 13 scenárov zo zadania.
5. **Nástroje:** skript na zlúčenie do jedného `main.c`, skript na vygenerovanie kostry a bot na meranie vyváženia.
6. **Dokumentácia:** README, rozhodnutia, karty úloh pre každého člena, otázky na obhajobu.
7. **Záverečná kontrola** (sekcia „Hotovo znamená“).

Ak je v zadaní alebo v tomto popise niečo nejasné alebo v rozpore, zvoľ rozumné riešenie, pokračuj a zapíš ho do `docs/rozhodnutia.md` (problém, možnosti, zvolené riešenie, prečo). Rozpor medzi zadaním a týmto popisom mi nahlás, prednosť má zadanie.

---

## Technické pravidlá

- Jazyk **C99**, iba štandardná knižnica (`stdio.h`, `stdlib.h`, `string.h`, `time.h`, `ctype.h`). Žiadne externé knižnice.
- Musí sa preložiť **bez varovaní** v `gcc -std=c99 -Wall -Wextra -pedantic`, v clang aj vo Visual Studiu (`cl /W3`). Nepoužívaj VLA, `getline`, POSIX funkcie ani rozšírenia GCC.
- **Výpisy len v ASCII** (slovenčina bez diakritiky), aby fungovali v každej konzole.
- Identifikátory po anglicky (`init_map`, `game_move` …), komentáre po slovensky bez diakritiky.
- Bez globálnych premenných (výnimkou sú `const` tabuľky). Stav hry sa odovzdáva ako `GameState *`.
- Krátke funkcie (ideálne do 40 riadkov), čitateľné aj pre začiatočníka. Nič „chytré“: žiadne ukazovatele na funkcie, žiadne zložité makrá, žiadna dynamická alokácia, ak nie je nutná.
- Každé magické číslo je pomenovaná konštanta v `rescue.h`, aby sa dala hra ľahko vyvažovať.
- **Náhoda:** všetka náhoda ide cez `rand()` inicializované seedom, cez pomocné funkcie `rand_range()` a `chance()`. Rovnaký seed a rovnaký vstup musia dať rovnaký priebeh hry.
- Vstup od hráča **iba** cez `get_user_choice(min, max)` (`fgets` + `strtol`). Písmená, prázdny riadok, čísla mimo rozsahu ani EOF program nezhodia ani nezacyklia.
- Testovateľnosť: logika (výpočty, zmeny stavu) je oddelená od výpisov a od čítania vstupu, aby sa dala testovať bez hrania.

---

## Funkcionalita hry

### Príbeh

Po silnom zemetrasení vedie hráč záchranný tím s terénnym vozidlom do postihnutej oblasti. Hľadá preživších, hospodári s palivom, vodou, jedlom, zdravotníckym a opravárenským materiálom a snaží sa vrátiť na základňu. Svet sa mení podľa rozhodnutí hráča a náhodných udalostí.

### Začiatočný stav

| Zdroj | Hodnota |
|---|---|
| Palivo | 100 |
| Voda | 20 |
| Jedlo | 10 |
| Zdravotnícky materiál | 15 |
| Opravárenský materiál | 10 (odhad, zadanie ho neuvádza) |
| Stav vozidla | 100 % |
| Sily tímu | 100 % |

### Seed

- Seed z argumentu (`./rescue 42`), inak sa program opýta: vlastné číslo, alebo `0` = `time(NULL)`.
- Použitý seed sa vypíše na začiatku aj v záverečnom hodnotení.

### Mapa

- Mriežka 5 × 5, 6 až 10 lokácií, základňa (index 0) v strede mriežky.
- Generovanie: začni zo základne, novú lokáciu vždy pripoj k náhodnej existujúcej lokácii na voľné susedné políčko mriežky. Mapa je tak vždy súvislá. Cesty sú obojsmerné.
- Medzi susednými lokáciami, ktoré ešte nie sú prepojené, pridaj cestu s pravdepodobnosťou 35 % (slučky).
- Každá lokácia má: názov (z tabuľky názvov, bez opakovania), terén (cesta, les, hory, dedina, rieka), stav (bezpečná 40 %, poškodená 35 %, nebezpečná 25 %), nebezpečenstvo (žiadne, poškodená cesta, požiar, zosuv), susedov na S/J/V/Z (`-1` = cesta neexistuje) a príznak zablokovania pre každý smer.
- Preživší sú na ~65 % lokácií (1 až 4 ľudia, z toho náhodný počet zranených), **vždy aspoň na dvoch lokáciách**. Základňa je bezpečná, má terén „základňa“ a nie sú na nej preživší.

### Ovládanie

Po každom kroku sa vypíše stav tímu, aktuálna lokácia (názov, terén, stav, nebezpečenstvo, preživší) a dostupné smery (aj zablokované, s označením).

| Voľba | Akcia |
|---|---|
| 1 – 4 | Ísť na sever, juh, východ, západ |
| 5 | Opraviť vozidlo |
| 6 | Prerušiť výpravu |

Situačné rozhodnutia: preživší na mieste (pomôcť / pokračovať), zosuv pôdy, porucha motora, zablokovaná cesta.

### Pohyb, palivo a vozidlo

| Terén cieľa | Palivo | Opotrebenie vozidla |
|---|---|---|
| Základňa / cesta | 5 | 1 % |
| Dedina | 6 | 1 % |
| Les | 8 | 2 % |
| Rieka | 9 | 3 % |
| Hory | 12 | 4 % |

- Poškodený cieľ: +2 paliva, +1 % opotrebenia. Nebezpečný cieľ: +4 paliva, +2 % opotrebenia. K opotrebeniu sa pridáva náhodných 0 – 1 %.
- Odmietnutý pohyb (neexistujúci smer, málo paliva) nespotrebuje nič a nepočíta sa ako krok.
- **Zablokovaná cesta:** keď hráč vyberie zablokovaný smer, ponúkne sa odstránenie prekážky (rovnaké pravidlá ako „odstrániť“ pri zosuve) alebo návrat do menu.
- **Pokazené vozidlo** (po poruche motora) hru neukončí. Tím môže vozidlo opraviť, alebo ísť pešo: bez paliva, za 10 % síl, presun trvá 2 kroky.
- **Oprava (voľba 5):** stojí 3 opravárenského materiálu, vráti 20 % stavu (najviac na 100 %). Ak je vozidlo pokazené, oprava sa podarí so 75 % pravdepodobnosťou a materiál sa spotrebuje aj pri neúspechu. Bez materiálu sa oprava nedá spraviť.

### Kroky, voda, jedlo, sily

- Každá úspešná akcia (presun, záchrana, oprava, odstránenie prekážky) je krok. Niektoré akcie trvajú 2 kroky.
- Voda: −1 za každý krok. Jedlo: −1 za každý druhý krok.
- Pri zásobe 5 a menej program upozorní.
- Ak chýba voda alebo jedlo, tím stráca 20 % síl za krok. Pri 0 % síl výprava končí.

### Preživší

- Hráč volí: poskytnúť pomoc a zachrániť, alebo pokračovať ďalej.
- Zdraví ľudia sa zachránia vždy. Každý zranený stojí 2 zdravotníckeho materiálu.
- Ak materiál nestačí na všetkých, zachráni sa toľko, koľko sa dá, ostatní zostanú na mieste.
- Ak hráč pokračuje ďalej, ľudia zostanú na mieste a nezapočítajú sa.

### Náhodné udalosti

Po každom presune mimo základne nastane udalosť s 30 % pravdepodobnosťou. Po udalosti nasledujú dva presuny bez ďalšej udalosti.

| Udalosť | Váha | Efekt |
|---|---|---|
| Zosuv pôdy | 40 | Hráč volí: **obísť** (6 paliva, −4 % vozidla, 70 % úspech, pri neúspechu ďalších −8 % a návrat na predchádzajúcu lokáciu), **odstrániť** (2 kroky, −10 % síl, 60 % úspech, pri neúspechu návrat), **vrátiť sa** (4 paliva). |
| Ďalšie zemetrasenie | 25 | Vozidlo −8 až −20 %, jedna náhodná cesta sa zablokuje (v oboch smeroch), s 60 % pravdepodobnosťou sa zhorší stav jednej lokácie. |
| Porucha motora | 35 | Vozidlo prestane fungovať (stav −5 až −15 %, najmenej zostane 1 %). Hráč volí: pokúsiť sa o opravu (75 %, stojí 3 materiálu aj pri neúspechu), pokračovať pešo, alebo prerušiť výpravu. Nastáva len vtedy, keď vozidlo funguje, inak sa vyberie iná udalosť. |

### Koniec hry

**Úspech:** tím je na základni a zachránil aspoň 1 človeka. Má prednosť pred všetkými neúspechmi.

**Neúspech:**

| Dôvod | Podmienka |
|---|---|
| Došlo palivo | palivo nestačí na žiadny ďalší presun a vozidlo funguje (osobitná hláška, ak sa to stalo v nebezpečnej zóne) |
| Zničené vozidlo | stav vozidla 0 % |
| Vyčerpaný tím | sily 0 % |
| Uviaznutie | z miesta nevedie žiadna schodná cesta a tím nemá sily ani palivo na jej uvoľnenie |
| Časový limit | viac ako 200 krokov |
| Prerušenie | hráč výpravu prerušil |

**Záverečné hodnotenie:** výsledok a dôvod, zachránení (z koľkých na mape a v %), spotrebované aj zostávajúce zdroje, stav vozidla, sily tímu, počet krokov, počet náhodných udalostí, počet zvládnutých krízových situácií a seed. Ak tím niekoho zachránil, ale nedostal sa na základňu, výslovne to uveď.

### Rozšírenia

Teraz **neimplementuj**. Iba ich spíš do `docs/rozsirenia.md` s návrhom, ktoré moduly by sa zmenili: návrat na základňu ako voľba s doplnením zásob, kapacita vozidla, preživší spotrebúvajú zásoby, väčšia mapa s benzínkou a nemocnicou.

---

## Štruktúra projektu a kto čo robí

Rozdelenie súborov je navrhnuté tak, aby **každý súbor patril jednému človeku**. V Gite tak nevzniknú konflikty pri zlučovaní. Zachovaj ho. Ak potrebuješ zmenu, zapíš ju do `docs/rozhodnutia.md`.

| Súbor | Obsah | Vlastník | Týždeň podľa plánu |
|---|---|---|---|
| `src/rescue.h` | všetky `enum`, `struct`, konštanty | Michal + Kryštof | 2 |
| `src/utils.c/.h` | `get_user_choice`, `init_random`, `rand_range`, `chance` | Ondrej | 2 |
| `src/map.c/.h` | `init_map`, pomocné funkcie mapy, kontrola súvislosti | Michal | 3 |
| `src/display.c/.h` | `print_status`, `print_location`, prevody enumov na text | Kryštof | 3 |
| `src/menu.c/.h` | výpis menu, načítanie a overenie voľby | Ondrej | 3 |
| `src/game.c/.h` | herná slučka, `game_move`, prepojenie modulov | Michal | 3 – 4 |
| `src/vehicle.c/.h` | spotreba paliva a opotrebenie podľa terénu a stavu | Ondrej | 4 |
| `src/supplies.c/.h` | voda, jedlo, sily tímu, `game_advance_turn`, upozornenia | Kryštof | 4 |
| `src/repair.c/.h` | oprava vozidla | Matej | 4 |
| `src/survivors.c/.h` | záchrana preživších | Kryštof | 5 |
| `src/endgame.c/.h` | `check_game_over` | Michal | 5 |
| `src/summary.c/.h` | `print_summary` | Ondrej | 5 |
| `src/events.c/.h` | výber udalosti, odpočet po udalosti, zemetrasenie | Michal | 6 |
| `src/event_landslide.c/.h` | zosuv pôdy | Ondrej | 6 |
| `src/event_engine.c/.h` | porucha motora | Kryštof | 6 |
| `src/main.c` | vstupný bod | Michal | 3 |
| `tests/` | testovací rámec a všetky testy | Matej | 2 – 7 |
| `tools/` | zlúčenie do jedného súboru, generovanie kostry, bot | Michal | 7 |

Každý `.c` a `.h` súbor začína hlavičkou:

```c
/*
 * Subor:     vehicle.c
 * Ucel:      spotreba paliva a opotrebenie vozidla
 * Vlastnik:  Ondrej
 * Tyzden:    4
 */
```

### Značky pre generovanie kostry

Každú funkciu, ktorú nemá robiť Michal, obal značkami:

```c
/* @TASK ondrej fuel_cost: vypocet spotreby paliva podla terenu a stavu */
int fuel_cost(const Location *loc)
{
    /* @BEGIN */
    ...referencne telo...
    /* @END */
}
```

Skript `tools/make_skeleton.py` (Python 3, bez knižníc tretích strán) skopíruje projekt do `skeleton/` a telá medzi `@BEGIN`/`@END` nahradí stubom, ktorý sa preloží: vráti `0` / nič nespraví a má komentár `TODO (meno): ...` s popisom z `@TASK`. Kostra sa musí preložiť bez varovaní a hra v nej musí aspoň spustiť a ukončiť sa.

---

## Testy

- `tests/test_framework.h`: makrá `CHECK(podmienka, "popis")` a `TEST_SUMMARY()`, výpis `OK` / `FAIL`, návratový kód 1 pri chybe.
- Unit testy pre každý modul (`tests/test_utils.c`, `tests/test_map.c` …). Mapu testuj pre seedy 1 až 1000: počet lokácií, poloha a vlastnosti základne, obojsmernosť ciest, súvislosť, preživší aspoň na 2 miestach.
- **13 scenárov zo zadania:** každý ako samostatný test v `tests/test_scenarios.c`. Kde treba hrať, pusti hru s pevným seedom a pripraveným vstupom zo súboru (`tests/inputs/scenar_XX.txt`) a over výsledok.
- Test reprodukovateľnosti: dve hry s rovnakým seedom a vstupom dajú rovnaký výstup.
- Test odolnosti vstupu: písmená, prázdne riadky, obrovské čísla, EOF.
- Karta úlohy každého člena odkazuje na testy, ktoré musí jeho funkcia splniť.

---

## Nástroje a build

- `Makefile`: `make` (hra), `make test` (preklad a spustenie testov), `make single` (zlúčenie do `single/main.c` a jeho preklad), `make skeleton`, `make bot`, `make clean`.
- `build.bat`: preklad na Windowse cez gcc (MinGW) aj `cl`.
- `tools/merge_single.py`: zlúči všetky moduly do jedného `single/main.c` (hlavičky raz, bez lokálnych `#include`). Výsledok sa musí preložiť bez varovaní a správať sa rovnako ako modulárna verzia (over testom).
- `tools/bot.c`: hrá automaticky (náhodná a jednoduchá „rozumná“ stratégia) pre 1000 seedov a vypíše pomer výhier, priemernú dĺžku hry a najčastejšie dôvody prehry. Výsledky zapíš do `docs/vyvazenie.md`. Konštanty **nemeň**, iba navrhni úpravy.
- `.github/workflows/build.yml`: pri každom pull requeste preklad s `-Wall -Wextra -pedantic -Werror` a `make test`.

---

## Dokumentácia

Všetko po slovensky:

- `README.md`: o čom je hra, ako sa hrá, pravidlá a čísla, preklad a spustenie (Linux, Windows, Visual Studio), štruktúra projektu, kto čo robil, použitie AI (otvorene: „Kód vznikal s pomocou AI, každý člen rozumie svojej časti a vie ju vysvetliť.“).
- `docs/architektura.md`: moduly, ich závislosti (jednoduchý diagram v texte alebo Mermaid), hlavné dátové štruktúry, priebeh jedného ťahu.
- `docs/rozhodnutia.md`: všetky logické rozhodnutia v tvare „problém → možnosti → voľba → prečo“. Napríklad prečo sa mapa generuje pripájaním k existujúcim lokáciám, prečo `fgets` a nie `scanf`, prečo odpočet po udalosti, ako sa riešia nejasnosti zo zadania. **Toto je najdôležitejší dokument pre obhajobu.**
- `docs/testy.md`: tabuľka 13 scenárov (ID, popis, postup, očakávaný výsledok, test, stav).
- `docs/log-vyvoja.md`: tvoj priebežný denník, čo si urobil v ktorej fáze.
- `CHANGELOG.md`.
- **Karty úloh** `docs/ulohy/<meno>/tyzden-XX-<nazov>.md`, pre každú `@TASK`. Každá karta obsahuje:
  - cieľ jednou vetou a súvislosť s hrou,
  - súbor a presnú hlavičku funkcie (parametre, návratová hodnota),
  - pravidlá zo zadania s konkrétnymi číslami,
  - príklad vstupu a očakávaného výsledku,
  - ktoré testy musia prejsť a ako ich spustiť,
  - nápovedu, aké prvky C sa hodia (bez hotového riešenia),
  - **prompt pre AI** (pre Claude a Gemini), ktorý môže člen skopírovať: má mu pomôcť funkciu napísať aj vysvetliť,
  - **otázky na obhajobu** (3 – 5): čo by sa učiteľ mohol opýtať a na čo má vedieť odpovedať.
- Úlohy majú byť malé: **jeden člen má týždenne najviac 1 – 2 hodiny práce**. Ak je úloha väčšia, rozdeľ ju na viac kariet.
- `docs/ulohy/prehlad.md`: tabuľka všetkých kariet podľa týždňov a ľudí, v súlade s `docs/plan-projektu.md`.

---

## Hotovo znamená

- [ ] `make` aj `make single` prejdú bez varovaní v gcc s `-std=c99 -Wall -Wextra -pedantic`
- [ ] `make test` prejde, vrátane všetkých 13 scenárov
- [ ] rovnaký seed a vstup dajú rovnaký priebeh
- [ ] hra sa dá dohrať do výhry aj do každého typu prehry (ukáž mi seed a vstup pre každý)
- [ ] `make skeleton` vytvorí kostru, ktorá sa preloží a spustí
- [ ] bot vypísal štatistiky do `docs/vyvazenie.md`
- [ ] každá funkcia mimo Michalových má značky `@TASK` a kartu úlohy
- [ ] dokumentácia je kompletná a v `docs/rozhodnutia.md` sú zapísané všetky nejasnosti

Na konci mi napíš krátke zhrnutie: čo je hotové, čo zostalo nejasné, štatistiky z bota a návrh, ako kostru nahrať do tímového repozitára.

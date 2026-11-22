# Log vývoja referenčnej implementácie

## 2026-11-17 – Fáza 0: štart

- Prompt uložený do `docs/prompt.md` (neskôr ho Michal nahradil súborom `docs/prompt-claude-code.md`). Doplnený pokyn: radšej jednoduchšia verzia so solídnymi základmi.
- Priečinok bol prázdny: chýba `README.md`, `docs/plan-projektu.md`, `docs/dennik/` aj zadanie (`docs/zadanie.*`).
- Podľa pokynu (fáza 1) sa práca zastavila a čaká na zadanie.

## 2026-11-17 – Fáza 0: dohoda o rozsahu

- Michal schválil zjednodušený rozsah v1, štartovný opravárenský materiál 10 a git s občasnými commitmi. Zapísané v `docs/rozhodnutia.md` (R1 – R3).
- `git init` hotový. Zadanie stále chýba, ďalej sa čaká naň.

## 2026-11-17 – Fáza 1: kontrola podkladov

- Prečítané: `docs/prompt-claude-code.md`, `docs/plan-projektu.md`, `docs/dennik/*.md` (4 osobné denníky, `tyzden-01.md`).
- `README.md` neexistuje, `docs/testy.md` (Matejove scenáre) ani `docs/zoznam-dat.md` tiež nie.
- `prompt-claude-code.md` je prompt, nie text zadania od učiteľa. Pravidlá hry z neho stačia, ale 13 testovacích scenárov v ňom nie je.
- Rozpor: plán (časť 1, týždne 7 a 8) počíta s odovzdaním v jednom `main.c`, rozhodnutie R1 `merge_single.py` odložilo.
- Rozpor: plán (týždeň 6, Kryštof) má chôdzu pešo, R1 ju vypustila.
- Čaká sa na Michalovu odpoveď k týmto bodom.

## 2026-11-17 – Fáza 1: zadanie dodané

- Zadanie od učiteľa uložené do `docs/zadanie.md`.
- Porovnané s promptom: začiatočné zásoby, 12 povinných funkcií, 21 akceptačných kritérií a 13 scenárov sú pokryté.
- Chôdza pešo sa vracia (zadanie ju uvádza), R1 upravené. Pridané R4 (jazyk výpisov).
- Otvorené: jeden `main.c` na odovzdanie, správanie pri palive 0 (scenár 8), efekt nebezpečných miest.

## 2026-11-17 – Fáza 2: návrh architektúry

- Michal schválil odporúčania (palivo 0 → pešo, efekt nebezpečenstva). Odovzdáva sa celý priečinok, herná slučka je v `main.c`. Zapísané ako R5 – R7.
- Napísaná `docs/architektura.md`: moduly, závislosti, dátové štruktúry, priebeh ťahu, koniec hry, testy, kostra.
- `game.c` z promptu je rozdelený na `main.c` (slučka a dialógy) a `movement.c` (testovateľná logika presunu).
- Čaká sa na schválenie architektúry.

## 2026-11-17 – Fáza 3: implementácia

- Michal schválil architektúru („môže byť, začni pracovať“). Dialógy situácií sú v module, ktorý ich rieši.
- Napísané v poradí: `rescue.h` → `utils` → `map` → `display` → `menu` → `vehicle` + `supplies` + `movement` → `repair` → `survivors` → `endgame` + `summary` → `events` + `event_landslide` + `event_engine` → `main.c`.
- Prvý preklad: bez varovaní v gcc 16 (`-std=c99 -Wall -Wextra -pedantic`) aj v clang 23.
- Všetky funkcie mimo Michalových majú značky `@TASK` / `@BEGIN` / `@END` (45 v `src/`).

## 2026-11-17 – Fáza 4: testy

- `tests/test_framework.h` (`CHECK`, `TEST_SUMMARY`), `tests/test_helpers.c` (pevná testovacia mapa, spustenie hry so vstupom zo súboru).
- Unit testy pre každý modul, `test_map` pre seedy 1 – 1000, `test_scenarios` so všetkými 13 scenármi a so všetkými dosiahnuteľnými koncami hry.
- Testy našli chybu: `fuel_is_short` hlásila „došlo palivo“ aj vtedy, keď boli všetky cesty zablokované. Opravené (správne je uviaznutie).
- Seed a vstup pre každý koniec hry sa našli náhodným hľadaním (~20 000 hier). Zničené vozidlo ani časový limit sa nenašli: hra trvá najviac ~26 krokov, lebo voda a jedlo sa minú skôr. Najnižší stav vozidla bol 7 %. Obe podmienky sú poistky a overujú ich unit testy (R11).
- Kontrola so sanitizérmi (ASan a UBSan): všetky testy a 400 náhodných hier s nezmyselným vstupom bez chyby.
- Spolu 171 kontrol, všetky prechádzajú.

## 2026-11-17 – Fáza 5: nástroje

- `tools/make_skeleton.py`: kostra do `skeleton/`, stuby podľa návratového typu, `(void)parameter`, voľba `--keep-weeks N`. Skript overí preklad kostry aj testov s `-Werror` a že hra skončí pri prázdnom vstupe.
- Matej dostal ako úlohy testy Michalových modulov (11 testovacích funkcií označených `@TASK matej`). Testy funkcií ostatných zostávajú v kostre celé, aby si každý overil svoju prácu (R12).
- Kostra: 56 úloh, preloží sa bez varovaní, hra sa spustí a skončí, testy zlyhávajú očakávane a nič sa nezasekne.
- Opravený súčet: celkový počet kontrol bol v predchádzajúcom zápise zle spočítaný. Po pridaní `test_display` je ich 180.

## 2026-11-17 – Fáza 6: vyváženie a dokumentácia

- `tools/bot.py` (R14): interaktívny bot v Pythone so stratégiami náhodná, rozumná a dôkladná, 1000 seedov. Výsledky sú v `docs/vyvazenie.md`. Hlavné zistenie: výhra je príliš ľahká (rozumný bot 98,8 % za ~5 krokov) a príchod na základňu hru vždy ukončí. Konštanty sa nemenili, sú tam iba návrhy.
- `map.c`: `strcpy` nahradené `snprintf` (kvôli varovaniu C4996 v `cl /W3`).
- Pridaný `tests/test_display.c` (prevody enumov na text).
- Dokumentácia: `README.md`, `CHANGELOG.md`, `docs/testy.md`, `docs/rozsirenia.md`, `docs/vyvazenie.md`, rozhodnutia R8 – R28, aktualizovaná `docs/architektura.md`.
- Karty úloh: 21 kariet v `docs/ulohy/<meno>/` a `docs/ulohy/prehlad.md`. Všetkých 56 funkcií `@TASK` je na kartách (overené skriptom). Michal má otázky na obhajobu v `docs/ulohy/michal/obhajoba.md`.

## 2026-11-17 – Fáza 7: záverečná kontrola

- `make`: bez varovaní v gcc 16 aj clang 23, aj s `-Werror`.
- `make test`: 180 OK, 0 FAIL, vrátane 13 scenárov a 6 koncov hry.
- Rovnaký seed a vstup dajú bajt po bajte rovnaký výstup.
- `make skeleton`: 56 úloh, kostra aj testy sa preložia s `-Werror`, hra sa spustí a skončí, `make test` v kostre skončí chybou (očakávané) a nezasekne sa.
- Neoverené: preklad vo Visual Studiu (`cl /W3`), nie je k dispozícii.
- Odložené podľa R1 / R5: `make single`, `merge_single.py`, CI, `build.bat`.

## 2026-11-22 – QoL: mazanie terminálu

- Michalova požiadavka: stav má byť vždy v čistom termináli. `clear_screen` v `main.c` sa volá po štarte a po každej voľbe v hlavnom menu (R29). Výsledok akcie zostane na novej obrazovke nad stavom.
- `make` bez varovaní, `make test` 180 OK, bot funguje bez zmeny.

## 2026-11-22 – Zjednodušenie (verzia 2, R30)

- Michalova požiadavka: kód je na začiatočníkov „preinžinierovaný“. Schválil návrh zlúčiť moduly a vypustiť veci nad rámec zadania. Pri práci treba stále dodržať, kto čo robí podľa plánu.
- Súbory: 15 modulov → `utils`, `map`, `team`, `display`, `survivors`, `events` + `main.c` a `rescue.h`. Vlastníctvo po funkciách, značka `@TASK meno tyzden funkcia` (týždeň pribudol, `--keep-weeks` sa riadi ním). Rozdelenie podľa plánu je zachované (prehľad v `docs/ulohy/prehlad.md`).
- Vypustené: prehra „zničené vozidlo“ (0 % = pešo), osobitná prehra „došlo palivo“, odstraňovanie prekážky na zablokovanej ceste, rozdelenie akcií na pravidlo a dialóg, testy so spustením celej hry. Štruktúra `Stats` je zlúčená do `GameState`, enumy `MoveResult`, `RepairResult` a `EventType` sú zrušené.
- Pri skúšaní koncov hry sa našla chyba návrhu: zemetrasenie mohlo zablokovať jedinú cestu z miesta a tím s plnými silami okamžite prehral. Teraz sa blokuje iba cesta, po ktorej je mapa stále súvislá, a ak sa nedá zablokovať nič, zhorší sa miesto (R21).
- Rozsah: ~1 250 riadkov hry (predtým 2 250), ~630 riadkov testov (predtým 1 300), 25 úloh (predtým 56), 18 kariet.
- Testy: 61 kontrol, všetky prechádzajú. gcc a clang s `-Werror` bez varovaní. Testy a 400 náhodných hier pod ASan a UBSan bez chyby.
- Bot: rozumná stratégia 99,4 % výhier, dôkladná 97,2 %, náhodná 64,0 % (`docs/vyvazenie.md`).
- Dokumentácia prepísaná: `rozhodnutia.md` (verzia 2, R30, R31), `architektura.md`, `testy.md`, `vyvazenie.md`, README, karty úloh, `prehlad.md`, `michal/obhajoba.md`.

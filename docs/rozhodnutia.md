# Rozhodnutia

Každé rozhodnutie je v tvare **problém → možnosti → voľba → prečo**. Toto je najdôležitejší dokument pre obhajobu.

> Verzia 2 (22. 11. 2026) po zjednodušení (R30). Pôvodná verzia s 15 modulmi je v Gite (commit `31d27b1`). Čísla rozhodnutí sa nemenili; zrušené rozhodnutia sú označené.

---

## Rozsah a organizácia

### R1: Jednoduché jadro, rozšírenia neskôr (schválil Michal)

- **Problém:** Tím sú začiatočníci, referencia má byť základ, na ktorom sa dá ďalej stavať.
- **Voľba:** Iba povinné funkcie zo zadania a malé doplnky, ktoré zadanie priamo spomína (chôdza pešo, nebezpečné miesta). Odložené: zlúčenie do jedného súboru (R5), CI, `build.bat`, bot v C (R14), rozšírenia (`docs/rozsirenia.md`).
- **Prečo:** Menej kódu sa ľahšie vysvetľuje pri obhajobe.

### R2: Opravárenský materiál na začiatku = 10 (schválil Michal)

- **Problém:** Zadanie začiatočný opravárenský materiál neuvádza, scenár 7 ho potrebuje.
- **Voľba:** `START_REPAIR_KIT 10`. Pri cene 3 vystačí na 3 opravy.

### R3: Git v referencii

- Referencia je súkromný repozitár s občasnými commitmi. Tímový repozitár dostane iba kostru a karty úloh.

### R4: Výpisy po slovensky bez diakritiky

- **Problém:** Zadanie je po česky, tím je slovenský, konzoly (najmä Windows `cmd`) nemusia zvládať diakritiku.
- **Voľba:** Slovenčina bez diakritiky, ukážky zo zadania voľne preložené.

### R5: Odovzdáva sa celý priečinok, herná slučka je v `main.c` (schválil Michal)

- **Možnosti:** (a) zlúčiť všetko do jedného `main.c`, (b) priečinok s modulmi.
- **Voľba:** (b). `main.c` má `main()`, seed, začiatok hry a hernú slučku. Ostatné je v moduloch.
- **Prečo:** `main.c` je srdce hry, ktoré sa dá prečítať zhora nadol. Testy nemôžu prilinkovať `main.c` (mal by druhú funkciu `main`), preto je presun (`move_team`) v `map.c` a koniec hry (`check_game_over`) v `team.c`.

### R30: Zjednodušenie na 6 modulov (22. 11. 2026, schválil Michal)

- **Problém:** Prvá verzia mala 15 modulov, 56 úloh, 2 250 riadkov hry a 1 300 riadkov testov. Na začiatočníkov to bolo „preinžinierované“.
- **Možnosti:** (a) nechať, (b) zlúčiť súbory a vypustiť veci nad rámec zadania, (c) začať odznova.
- **Voľba:** (b).
  - **Súbory:** `rescue.h`, `main.c`, `utils.c`, `map.c`, `team.c`, `display.c`, `survivors.c`, `events.c`. Vlastníctvo je **po funkciách**, nie po súboroch (pri každej funkcii je značka `@TASK meno`, hlavička súboru uvádza všetkých vlastníkov).
  - **Vypustené:** samostatná prehra „zničené vozidlo“ (vozidlo na 0 % je iba nepojazdné, R6), osobitná prehra „došlo palivo“ (je súčasťou „tím nemôže pokračovať“, R19), odstraňovanie prekážky na ceste zablokovanej zemetrasením (R22), rozdelenie každej akcie na „pravidlo“ a „dialóg“ (R24), testy, ktoré spúšťajú celú hru.
  - **Testy:** 5 testovacích programov, 61 kontrol, ~630 riadkov. Scenáre so spustením celej hry sa overujú ručne podľa `docs/testy.md`.
- **Prečo:** Hra sa hrá rovnako, ale kódu je približne o polovicu menej: ~1 250 riadkov hry vrátane hlavičiek (predtým 2 250) a ~630 riadkov testov (predtým 1 300). Tím má 25 úloh namiesto 56, asi 1 hodinu na človeka a týždeň.
- **Cena:** Viac ľudí v jednom súbore (`team.c`, `display.c`, `events.c`). Konflikty v Gite hrozia iba vtedy, keď dvaja upravia tú istú funkciu, a to sa pri tomto rozdelení nestáva.

### R12: Matejove úlohy sú testy Michalových častí

- **Problém:** Matej je tester. Testy funkcií ostatných musia byť v kostre hotové, aby si každý overil svoju prácu.
- **Voľba:** Matej programuje opravu vozidla (týždeň 4, podľa plánu) a testy častí, ktoré sú v kostre hotové od Michala: mapa (3), koniec hry (5), odpočet a zemetrasenie (6). K tomu prvý test s `CHECK` (2) a ručné prejdenie scenárov (7).
- **Prečo:** Matej píše skutočné testy, ktoré môžu hneď prejsť, a nikto nečaká na cudzí kód.

### R14: Bot v Pythone namiesto C

- **Voľba:** `tools/bot.py` spúšťa skutočnú hru, číta výstup a odpovedá cez vstup (tri stratégie). Výsledky sú v `docs/vyvazenie.md`.
- **Prečo:** Hru netreba meniť a bot testuje presne to, čo hrá človek.

---

## Vstup a náhoda

### R8: Vstup cez `fgets` + `strtol`, pri konci vstupu posledná voľba

- **Problém:** Hráč môže zadať písmená, prázdny riadok, obrovské číslo alebo ukončiť vstup (Ctrl+D / Ctrl+Z).
- **Možnosti:** `scanf("%d")`; `fgets` + `strtol`.
- **Voľba:** `get_user_choice(min, max)` prečíta celý riadok (`fgets`) a prevedie ho (`strtol`). Neplatné sú písmená, prázdny riadok, číslo s textom („2abc“), číslo mimo rozsahu a príliš dlhý riadok. **Pri EOF vráti `max`**, preto je posledná voľba každého menu vždy bezpečná (prerušiť, pokračovať ďalej, vrátiť sa).
- **Prečo:** `scanf` nechá pri písmene vstup v bufferi a menu sa točí donekonečna. Bez pravidla pre EOF by sa hra pri skončenom vstupe pýtala stále znova.

### R27: Seed

- **Voľba:** Seed je z argumentu (`./rescue 42`). Bez argumentu sa program opýta, `0` (aj neplatný argument) znamená `time(NULL)`. Seed sa vypíše na začiatku aj v hodnotení.
- **Prečo:** Zadanie chce, aby sa dal počiatočný stav náhody ovplyvniť (scenár 9). Všetka náhoda ide cez `rand_range` a `chance`.

---

## Mapa a pohyb

### R9: Mapa sa generuje pripájaním k existujúcim miestam

- **Problém:** Mapa musí byť súvislá a generovanie musí vždy skončiť. Riziká zo zadania: „mapa príliš malá“, „zlá práca s hranicami mapy“.
- **Možnosti:** (a) náhodne rozhodiť miesta a overovať súvislosť, (b) každé nové miesto pripojiť k existujúcemu.
- **Voľba:** (b). Spíšu sa všetky voľné políčka vedľa existujúcich miest a jedno sa náhodne vyberie. Potom sa s pravdepodobnosťou 35 % pridajú cesty medzi susedmi (slučky). Hranice stráži `neighbor_cell`.
- **Prečo:** Súvislosť platí z konštrukcie. Výber zo zoznamu nikdy nezacyklí ani v kostre, kde náhoda vracia stále 0. Test to overí pre 1000 seedov.

### R6: Vozidlo, ktoré nejde, znamená chôdzu pešo (schválil Michal)

- **Problém:** Scenár 8: „Palivo klesne na nulu → vozidlo už nejde použiť bežným spôsobom.“
- **Voľba:** Vozidlo nejde, keď je pokazený motor, stav je 0 % alebo palivo nestačí na daný presun (`vehicle_can_drive`). Vtedy tím ide pešo: 0 paliva, −10 % síl, 2 kroky. Hra končí, až keď tím nemôže ísť ani pešo (R19).
- **Prečo:** Zodpovedá zadaniu („pokračovat pěšky“) a všetky prípady pokrýva jedno pravidlo.

### R17: Chôdza pešo bez otázky

- **Voľba:** Keď vozidlo nejde, tím ide pešo automaticky a výpis to povie. Hráč sa rozhoduje inde: opraviť (voľba 5) alebo pri poruche motora „pokračovať pešo“.
- **Prečo:** Menej otázok, menej kódu.

### R7: Nebezpečné miesta majú malý efekt (schválil Michal)

- **Voľba:** Nebezpečenstvo je iba na poškodených a nebezpečných miestach. Požiar −5 % síl pri príchode, zosuv +2 paliva, poškodená cesta +1 % opotrebenia.
- **Prečo:** Povinná funkcia 6. Každé nebezpečenstvo má viditeľný dopad za cenu jednej konštanty.

### R15: Čo je krok

| Akcia | Kroky |
|---|---|
| presun vozidlom | 1 |
| presun pešo | 2 |
| záchrana (ak sa niekto zachránil) | 1 |
| oprava (aj neúspešná, materiál sa minul) | 1 |
| zosuv: obísť / vrátiť sa vozidlom | 1 |
| zosuv: odstrániť / vrátiť sa pešo | 2 |
| odmietnutý presun, zbytočná oprava, oprava bez materiálu | 0 |

- **Prečo:** Krok je čas. Keď sa nič nestalo, čas neplynie (scenár 3: „výprava pokračuje beze zmeny“).

### R13: Strata síl pri nedostatku vody alebo jedla

- **Voľba:** V každom kroku voda −1, každý druhý krok jedlo −1 (nikdy pod 0). Ak je potom voda alebo jedlo na 0, sily −20 %.
- **Prečo:** Jedno pravidlo, ktoré sa dá povedať jednou vetou.

---

## Udalosti

### R10: Po udalosti dva presuny bez udalosti

- **Problém:** Riziko zo zadania: „některé náhodné události mohou být příliš časté“.
- **Voľba:** Po udalosti `event_pause = 2`, každý presun mimo základne ju zníži. Kým je väčšia ako 0, udalosť nenastane.

### R16: Zosuv pôdy nastáva po príchode do cieľa

- **Voľba:** Tím je po presune v cieli a zosuv „zatarasí cestu“, ktorou prišiel. Úspešná obchádzka alebo odstránenie = tím zostane. Neúspech alebo návrat = späť na predchádzajúce miesto. Obísť sa dá iba pojazdným vozidlom so 6 palivami, vrátiť sa dá vždy (vozidlom, inak pešo).
- **Prečo:** Cena presunu je už zaplatená, nič netreba vracať. Tri voľby majú rôzne následky (akceptačné kritérium 15).

### R21: Zemetrasenie nikdy neodreže miesto

- **Problém:** Riziko zo zadania: „náhodné události mohou způsobit neřešitelnou situaci“. Pri skúšaní sa stalo, že zemetrasenie zablokovalo jedinú cestu z miesta a tím s plnými silami okamžite prehral.
- **Voľba:** Zemetrasenie skúša voľné cesty od náhodnej. Cestu zablokuje (v oboch smeroch) iba vtedy, keď je mapa potom stále súvislá (`map_is_connected` počíta iba voľné cesty). S pravdepodobnosťou 60 % sa zhorší stav jedného miesta (nie základne). Ak sa žiadna cesta zablokovať nedala, miesto sa zhorší vždy.
- **Prečo:** Zablokovaná cesta znamená obchádzku, nie istú prehru. Scenár 10 („změní se stav alespoň části oblasti“) platí vždy.

### R22: Zablokovaná cesta sa nedá odstrániť (zmenené v R30)

- **Voľba:** Cesta zablokovaná zemetrasením je neprejazdná do konca hry. Prekážka sa odstraňuje iba pri zosuve pôdy.
- **Prečo:** Odpadlo jedno menu a jedna funkcia. Vďaka R21 tím vždy nájde inú cestu.

### R18: Zvládnutá krízová situácia

- **Voľba:** Úspešná obchádzka alebo odstránenie pri zosuve a úspešná oprava hneď po poruche motora.

---

## Koniec hry

### R20: Úspech hneď pri príchode na základňu

- **Voľba:** Tím je na základni a má aspoň 1 zachráneného → úspech, s prednosťou pred neúspechmi.
- **Dôsledok:** Hra je ľahká (`docs/vyvazenie.md`). Rozšírenie „návrat na základňu ako voľba“ by to zmenilo.

### R19: Tím nemôže pokračovať (zjednodušené v R30)

- **Voľba:** Tím môže pokračovať, ak existuje voľná cesta, kam sa dá ísť vozidlom alebo pešo (sily > 10 %), alebo ak sa dá opraviť nepojazdné vozidlo (materiál ≥ 3). Inak výprava končí s dôvodom „vozidlo nejde (porucha alebo palivo) a tím nevládze ísť pešo“.
- **Prečo:** Riziko zo zadania: „může vzniknout situace, kdy už není možné pokračovat, ale program to nerozpozná“. Hranica 10 % je cena chôdze.

### R11: Časový limit je poistka (zmenené v R30)

- **Voľba:** Viac ako 200 krokov = prehra. Pri súčasných zásobách hra trvá najviac ~26 krokov, takže je to iba poistka (overuje ju unit test). Samostatná prehra „zničené vozidlo“ bola zrušená: vozidlo na 0 % je nepojazdné (R6).
- **Prečo:** Zadanie medzi rizikami uvádza „výprava může trvat příliš dlouho“.

### R23: Spotrebované zdroje = začiatok − zostatok

- **Prečo:** Nič sa nedopĺňa, netreba ďalšie počítadlá. Pri doplňovaní na základni (rozšírenie) by pribudli.

### R28: Upozornenia na nízke zásoby

- **Voľba:** Pri 5 a menej: voda, jedlo, zdravotnícky materiál, palivo. Pri nulovej vode alebo jedle aj veta, že tím slabne.

---

## Kód a kostra

### R24: Akcia s otázkou je jedna funkcia (zmenené v R30)

- **Problém:** Prvá verzia mala pre každú akciu tri funkcie (pravidlo, otázka, celý dialóg), aby sa pravidlo dalo testovať bez klávesnice.
- **Voľba:** Akcia je jedna funkcia, ktorá sa opýta, rozhodne a vypíše výsledok (`handle_survivors`, `landslide`, `engine_failure`). Testy jej pripravia odpoveď cez `set_input("1\n")`.
- **Prečo:** Menej funkcií a začiatočník vidí celú akciu na jednom mieste. Testovať sa dá aj tak.

### R25: Neplatná voľba v hlavnom menu výpravu preruší

- **Problém:** V kostre vracia prázdny stub `get_user_choice` vždy 0 a hra by sa točila donekonečna.
- **Voľba:** Voľba mimo 1 – 5 sa v `main.c` berie ako prerušenie. V hotovej hre sa to stať nemôže.

### R26: Funkcie, ktoré píše tím, nie sú `static`

- **Problém:** Ak by stub nahradil `static` funkciu aj jej volajúceho, prekladač hlási „nepoužitá funkcia“ a s `-Werror` sa kostra nepreloží.
- **Voľba:** `static` majú iba Michalove pomocné funkcie, ktoré v kostre zostávajú celé.

### R29: Po každej akcii sa terminál vymaže (požiadavka Michala)

- **Možnosti:** (a) mazať na začiatku ťahu, (b) mazať hneď po voľbe v hlavnom menu, (c) čakať na Enter.
- **Voľba:** (b). Nová obrazovka ukáže výsledok akcie a pod ním aktuálny stav a menu. Na Windows `system("cls")`, inde ANSI sekvencia `\033[H\033[2J\033[3J` (ako príkaz `clear`).
- **Prečo:** Pri (a) by výsledok akcie zmizol skôr, než si ho hráč prečíta. Pri (c) by sa menil vstup. ANSI sekvencia je obyčajný text, takže hra zostáva v čistom C99.

### R31: Konštanty iba pre pravidlá hry (22. 11. 2026, súčasť R30)

- **Problém:** Pravidlo „každé magické číslo je konštanta“ viedlo k desiatkam konštánt aj pre veci, ktoré sa nikdy nemenia.
- **Voľba:** Konštanty v `rescue.h` sú iba čísla z pravidiel hry, ktoré sa môžu pri vyvažovaní meniť (zásoby, ceny, šance, váhy). Priamo v kóde sú: 100 ako maximum percent, čísla volieb v menu (vedľa ich výpisu), veľkosť buffra pri čítaní (64), 4 smery.
- **Prečo:** `rescue.h` sa skrátil zo 76 na 61 konštánt (bez strážnej `RESCUE_H` 75 → 60) a ostali v ňom iba čísla, s ktorými sa naozaj vyvažuje. Číslo voľby pri jej texte (`1 - obist`) sa číta ľahšie ako konštanta definovaná inde.

# Rozhodnutia

Každé rozhodnutie je v tvare: **problém → možnosti → voľba → prečo**.

## R1: Rozsah prvej verzie (2026-11-17, schválil Michal)

- **Problém:** Pôvodný prompt obsahuje veľa funkcií aj nástrojov. Tím sú začiatočníci a referencia má byť základ, na ktorom sa dá ďalej stavať.
- **Možnosti:** (a) implementovať všetko naraz, (b) jednoduchšie jadro, ostatné odložiť do rozšírení.
- **Voľba:** (b).
  - Naplno: mapa 5x5 (súvislá, obojsmerné cesty, slučky), pohyb, palivo a opotrebenie podľa terénu, voda, jedlo, sily, preživší, oprava, koniec hry, záverečné hodnotenie, seed, odolný vstup, generátor kostry, `@TASK` značky, testy, karty úloh.
  - Zjednodušené: nebezpečenstvo lokality (požiar, zosuv) je len text bez efektu; zablokovaná cesta sa odstraňuje jednoducho (krok, sily, šanca) bez ďalšieho podmenu.
  - Odložené: bot na vyváženie, `merge_single.py` (hra nebude v jednom `main.c`), GitHub CI, `build.bat`.
- **Prečo:** Menej zložitých stavov znamená menej chýb a kratšie karty úloh. Odložené časti sa dajú doplniť bez zmeny dátových štruktúr.
- **Úprava (2026-11-17):** Chôdza pešo sa vracia do rozsahu. Zadanie ju výslovne uvádza pri poruche motora („pokračovat pěšky“) a zadanie má prednosť.

## R2: Opravárenský materiál na začiatku = 10 (2026-11-17, schválil Michal)

- **Problém:** Zadanie začiatočný opravárenský materiál neuvádza (overené v `docs/zadanie.md`), hoci scenár 7 ho potrebuje.
- **Možnosti:** 0 (oprava by nebola možná), 10, iná hodnota.
- **Voľba:** 10, konštanta `START_REPAIR_KIT` v `rescue.h`.
- **Prečo:** Pri cene 3 za opravu vystačí na 3 opravy. Oprava tak je zmysluplná, ale nie je neobmedzená. Hodnota sa dá ľahko zmeniť.

## R3: Git v referencii

- **Voľba:** Referencia je git repozitár, commity sa robia zriedka (po väčších fázach). Slúži ako referenčný bod, nie na záznam priebežnej práce tímu.

## R4: Jazyk výpisov

- **Problém:** Zadanie je po česky, tím je slovenský a prompt chce výpisy v ASCII.
- **Možnosti:** čeština, slovenčina, s diakritikou alebo bez nej.
- **Voľba:** slovenčina bez diakritiky. Ukážkové obrazovky zo zadania sa prekladajú voľne (napr. „Nachadzate sa na zakladni. Dostupne smery: sever, vychod.“).
- **Prečo:** ASCII funguje v každej konzole vrátane Windows `cmd`. Zadanie pri ukážkach píše „například“, presné znenie teda nepredpisuje.

## R5: Odovzdáva sa celý priečinok, herná slučka je v `main.c` (2026-11-17, schválil Michal)

- **Problém:** Plán počítal s odovzdaním jedného zlúčeného `main.c`, prompt so súborom `game.c` pre hernú slučku.
- **Možnosti:** (a) zlúčiť všetko do jedného `main.c` skriptom, (b) odovzdať priečinok s modulmi a hernú slučku dať do `main.c`.
- **Voľba:** (b). `main.c` obsahuje `main()`, hernú slučku a dialógy, ktoré spájajú moduly. `merge_single.py` sa nerobí. Pravidlá bez vstupu a výstupu sú v moduloch.
- **Prečo:** Michal chce, aby `main.c` bol srdcom hry a ostatné časti boli vo vlastných súboroch. Testy nemôžu prilinkovať `main.c` (mal by druhú funkciu `main`), preto testovateľná logika presunu ide do modulu `movement.c` (Michal).

## R6: Palivo na nule = vozidlo je nepojazdné, tím ide pešo (2026-11-17, schválil Michal)

- **Problém:** Scenár 8 hovorí: „Palivo klesne na nulu → vozidlo už nejde použiť bežným spôsobom.“ Prompt pri nedostatku paliva hru ukončil.
- **Možnosti:** (a) prehra „došlo palivo“, (b) nepojazdné vozidlo, tím pokračuje pešo.
- **Voľba:** (b). Vozidlo je nepojazdné, keď je pokazené (porucha motora) alebo nemá palivo na daný presun. Vtedy tím ide pešo: 0 paliva, −10 % síl, 2 kroky. Výprava končí, až keď tím nemôže pokračovať ani pešo. Dôvod sa potom vypíše ako „doslo palivo“ (s osobitnou hláškou v nebezpečnej zóne) alebo ako „uviaznutie“.
- **Prečo:** Presne zodpovedá textu scenára 8. Pokazené vozidlo aj vozidlo bez paliva sa riadia jedným pravidlom, takže kód je jednoduchší.

## R7: Nebezpečné miesta majú malý efekt (2026-11-17, schválil Michal)

- **Problém:** Nebezpečné miesta sú povinná funkcia č. 6. Iba text by bol pri obhajobe slabý.
- **Voľba:** Nebezpečenstvo je iba na poškodených a nebezpečných miestach (bezpečné miesto = žiadne). Efekt pri príchode: požiar −5 % síl, poškodená cesta +1 % opotrebenia, zosuv +2 paliva (iba keď sa ide vozidlom).
- **Prečo:** Tri konštanty a pár riadkov kódu. Každé nebezpečenstvo má viditeľný a vysvetliteľný dopad.

---

# Rozhodnutia z implementácie

## R8: Vstup cez `fgets` + `strtol`, pri EOF posledná voľba

- **Problém:** Hráč môže zadať písmená, prázdny riadok, obrovské číslo alebo ukončiť vstup (Ctrl+D / Ctrl+Z). Riziko zo zadania: „hráč sa môže pokúsiť zadať neplatný príkaz“, „nekonečná slučka“.
- **Možnosti:** `scanf("%d")`; `getchar` po znakoch; `fgets` celého riadku + `strtol`.
- **Voľba:** `fgets` + `strtol` v `get_user_choice(min, max)`. Kontroluje sa, či je v riadku číslo, či za ním nie je iný text („2abc“) a či je v rozsahu. Príliš dlhý riadok sa zahodí celý. **Pri EOF funkcia vráti `max`** a posledná možnosť každého menu je preto vždy bezpečná (prerušiť, pokračovať ďalej, vrátiť sa, späť do menu).
- **Prečo:** `scanf` nechá pri písmene vstup v bufferi a menu sa točí donekonečna. `fgets` vždy prečíta celý riadok. Bez pravidla pre EOF by sa hra pri skončenom vstupe pýtala stále znova.

## R9: Mapa sa generuje pripájaním k existujúcim lokáciám, zo zoznamu kandidátov

- **Problém:** Mapa musí byť súvislá (všetky miesta dosiahnuteľné) a nesmie sa generovať donekonečna. Riziká: „mapa môže byť príliš malá“, „program môže zle pracovať s hranicami mapy“.
- **Možnosti:** (a) náhodne rozhodiť lokácie a potom overovať súvislosť a prípadne generovať znova, (b) každú novú lokáciu pripojiť k existujúcej.
- **Voľba:** (b). Pre každú novú lokáciu sa spíšu všetky dvojice (existujúca lokácia, smer na voľné políčko v mriežke) a jedna sa náhodne vyberie. Potom sa s pravdepodobnosťou 35 % pridajú cesty medzi susedmi (slučky). Hranice mriežky stráži jediná funkcia `neighbor_cell`.
- **Prečo:** Súvislosť platí z konštrukcie, nič sa nemusí opakovať. Zoznam kandidátov zaručí, že slučka vždy skončí. „Skúšaj náhodné políčko, kým sa netrafíš“ by sa pri prázdnych stuboch v kostre (náhoda vracia stále 0) zacyklilo. Test overí súvislosť pre 1000 seedov.

## R10: Po udalosti dva presuny bez udalosti

- **Problém:** Riziko zo zadania: „niektoré náhodné udalosti môžu byť príliš časté“.
- **Voľba:** Po udalosti sa nastaví `event_cooldown = 2`. Každý presun mimo základne odpočet zníži, a kým je väčší ako 0, udalosť nenastane.
- **Prečo:** Pri 30 % by mohli prísť tri udalosti za sebou a hráč by nemal čas reagovať. Odpočet je jedno celé číslo, ľahko sa testuje.

## R11: Zničené vozidlo a časový limit sú poistky

- **Problém:** Prompt uvádza tieto dva dôvody prehry. Pri súčasných číslach však hra trvá najviac ~26 krokov a vozidlo neklesne pod ~7 %.
- **Voľba:** Obe podmienky zostávajú v `check_game_over` a overujú ich unit testy (`test_endgame`). Seed a vstup, ktoré by k nim viedli, neexistujú. Návrhy, ako ich spraviť dosiahnuteľnými, sú v `docs/vyvazenie.md`.
- **Prečo:** Zadanie medzi rizikami uvádza „výprava môže trvať príliš dlho“. Limit krokov je istota, že hra skončí aj po budúcich zmenách konštánt.

## R12: Matejove úlohy sú testy Michalových modulov

- **Problém:** Matej je podľa plánu tester. Referenčné testy však musia byť v kostre celé, aby si ostatní overili svoje funkcie.
- **Voľba:** Testy funkcií Kryštofa a Ondreja zostávajú v kostre hotové. Matej dostane ako úlohy testy modulov, ktoré má v kostre hotové Michal: mapa, koniec hry, zemetrasenie a odpočet, scenáre so spustením hry (9, 12, 13). K tomu prvý test s `CHECK` (týždeň 2) a podľa plánu opravu vozidla (týždeň 4).
- **Prečo:** Matej píše skutočné testy, ktoré môžu hneď prejsť. Nikto nečaká na cudzí kód a každý má na svoju funkciu hotový test.

## R13: Strata síl pri nedostatku vody alebo jedla

- **Problém:** Prompt hovorí: „Ak chýba voda alebo jedlo, tím stráca 20 % síl za krok.“ Nie je jasné, či už v kroku, keď zásoba klesne na 0.
- **Voľba:** V každom kroku sa najprv spotrebuje voda (a každý druhý krok jedlo, nikdy pod 0). Ak je potom voda alebo jedlo na 0, sily klesnú o 20 %.
- **Prečo:** Jednoduché pravidlo („keď je na nule, tím slabne“), ktoré sa dá vysvetliť jednou vetou a otestovať.

## R14: Bot v Pythone namiesto C

- **Problém:** Bot v C bol v R1 odložený, ale meranie vyváženia je užitočné pre týždeň 7.
- **Voľba:** `tools/bot.py` spúšťa skutočnú hru, číta jej výstup a odpovedá cez vstup. Má tri stratégie.
- **Prečo:** Hru netreba meniť ani do nej pridávať „automatický režim“. Bot testuje presne to, čo hrá človek. Výsledky sú v `docs/vyvazenie.md`.

## R15: Čo je krok

- **Voľba:**

| Akcia | Kroky |
|---|---|
| presun vozidlom | 1 |
| presun pešo | 2 |
| záchrana (ak sa niekto zachránil) | 1 |
| oprava (aj neúspešná, lebo materiál sa minul) | 1 |
| odstránenie prekážky | 2 |
| obchádzka zosuvu, návrat pri zosuve | 1 (pešo 2) |
| odmietnutý presun, zbytočná oprava, oprava bez materiálu | 0 |

- **Prečo:** Krok je čas, ktorý akcia zabrala. Keď sa nič nestalo, čas neplynie (scenár 3: „výprava pokračuje beze zmeny“).

## R16: Zosuv pôdy nastáva po príchode do cieľa

- **Problém:** Zosuv je opísaný ako „cesta pred vami je zablokovaná“, ale udalosti sa vyhodnocujú „po presune“.
- **Voľba:** Tím je po presune v cieli a zosuv mu „zatarasí cestu“, ktorou prišiel do cieľa. Obchádzka alebo odstránenie s úspechom znamená, že tím v cieli zostane. Neúspech alebo návrat znamená, že sa vráti na predchádzajúcu lokáciu (`return_to_previous`). Obchádzku (vozidlom, 6 paliva) sa dá vybrať, iba keď je vozidlo pojazdné. Návrat ide vozidlom (4 paliva), inak pešo.
- **Prečo:** Ceny presunu sú už zaplatené, takže netreba nič vracať. Rozdiel medzi voľbami je viditeľný (akceptačné kritérium 15).

## R17: Keď vozidlo nemôže ísť, tím ide pešo automaticky

- **Možnosti:** pred každým presunom sa pýtať „ísť pešo?“, alebo ísť pešo automaticky.
- **Voľba:** automaticky. Výpis jasne povie „vozidlo je nepojazdné, tím išiel pešo (−10 % síl, 2 kroky)“. Hráč má možnosť voľby inde: najprv opraviť (voľba 5) alebo pri poruche motora vybrať pokračovanie pešo.
- **Prečo:** Menej otázok a menej kódu. Rozhodnutie aj tak urobil hráč, keď vozidlo neopravil.

## R18: Zvládnutá krízová situácia

- **Voľba:** Počíta sa úspešná obchádzka, úspešné odstránenie prekážky (pri zosuve aj na zablokovanej ceste) a úspešná oprava hneď po poruche motora.
- **Prečo:** Zadanie chce „počet zvládnutých krízových situácií“. Kríza je udalosť alebo prekážka, ktorú tím aktívne vyriešil.

## R19: Uviaznutie a „došlo palivo“

- **Voľba:** Tím môže pokračovať (`team_can_continue`), ak existuje aspoň jeden smer, ktorým sa dá ísť vozidlom (má palivo a motor ide) alebo pešo (sily > 10 %). Stačí aj zablokovaná cesta, ktorú vládze odstrániť (sily > 10 %), alebo pokazené vozidlo, ktoré sa dá opraviť a potom by niekam došlo. Ak nič z toho neplatí, je to „došlo palivo“, ak vozidlo funguje a palivo nestačí na žiadnu voľnú cestu (v nebezpečnej zóne s osobitnou hláškou). Inak je to „uviaznutie“.
- **Prečo:** Riziko zo zadania: „môže vzniknúť situácia, kedy už nie je možné pokračovať, ale program to nerozpozná“. Hranica „> 10 %“ zodpovedá tomu, že chôdza aj odstránenie stoja 10 % síl a pri 0 % tím prehrá.

## R20: Úspech hneď pri príchode na základňu

- **Voľba:** Podľa promptu: tím je na základni a má aspoň 1 zachráneného → úspech, s prednosťou pred neúspechmi. Hra sa ukončí automaticky.
- **Dôsledok:** Hra je ľahká (pozri `docs/vyvazenie.md`). Rozšírenie „návrat na základňu ako voľba“ by to zmenilo.

## R21: Zemetrasenie zablokuje náhodnú cestu na celej mape

- **Voľba:** Vyberie sa jedna zo všetkých voľných ciest (nielen pri tíme) a zablokuje sa v oboch smeroch. Zhoršenie stavu sa týka náhodnej lokácie okrem základne. Ak je už nebezpečná, nič sa nestane. Z bezpečnej sa stane poškodená a dostane nebezpečenstvo.
- **Prečo:** Zadanie: „zmení sa stav aspoň časti oblasti“. Blokovanie cesty nastane vždy, kým existuje voľná cesta.

## R22: Odstránenie prekážky na zablokovanej ceste tím neposunie

- **Voľba:** Úspech otvorí cestu (v oboch smeroch) a hráč sa vráti do menu. Presun si vyberie znova.
- **Prečo:** Odstránenie je samostatná akcia (2 kroky) a hráč sa po ňom môže rozhodnúť inak (napr. najprv opraviť).

## R23: Spotrebované zdroje = začiatok − zostatok

- **Prečo:** Vo verzii 1 sa nič nedopĺňa, takže netreba ďalšie počítadlá. Pri rozšírení s doplňovaním na základni sa do `Stats` pridajú.

## R24: Dialógy situácií sú v module, ktorý ich rieši

- **Voľba:** Pri preživších je dialóg v `survivors.c`, pri zosuve v `event_landslide.c`, pri poruche motora v `event_engine.c`. `menu.c` má hlavné menu a menu zablokovanej cesty. Herná slučka je v `main.c` (Michal), hoci plán v týždni 3 spomína pri Ondrejovi „jednoduchú hernú slučku“.
- **Prečo:** Kto píše pravidlo, píše aj otázku k nemu a vie ju vysvetliť. Súbory majú jedného vlastníka.

## R25: Kostra: neplatná voľba v hlavnom menu výpravu preruší

- **Problém:** V kostre vracia stub `get_user_choice` vždy 0 a hra by sa točila donekonečna.
- **Voľba:** Ak `main.c` dostane voľbu mimo 1 – 6, výpravu preruší. V hotovej hre sa to stať nemôže, lebo `get_user_choice` vráti iba číslo v rozsahu.
- **Prečo:** Kostra sa musí dať spustiť a ukončiť ešte pred tým, ako tím napíše svoje funkcie.

## R26: Pomocné funkcie úloh nie sú `static`

- **Problém:** Ak je `static` funkcia v kostre nahradená stubom a jej volajúci tiež, prekladač hlási „nepoužitá funkcia“ a s `-Werror` sa kostra nepreloží.
- **Voľba:** Funkcie, ktoré programuje tím, sú deklarované v hlavičke (napr. `parse_choice`, `treatable_injured`). `static` majú iba Michalove pomocné funkcie, ktoré v kostre zostávajú celé.
- **Prečo:** Kostra sa preloží bez varovaní a pomocné funkcie sa dajú testovať samostatne.

## R27: Seed

- **Voľba:** Seed je z argumentu (`./rescue 42`, rozsah 0 – 1 000 000). Pri neplatnom argumente sa program opýta. `0` znamená `time(NULL)`. Seed sa vypíše na začiatku aj v hodnotení.
- **Prečo:** Zadanie: „pre testovanie musí byť možné ovplyvniť počiatočný stav náhody“. Test scenára 9 porovná dva výstupy s rovnakým seedom znak po znaku.

## R28: Upozornenia na nízke zásoby

- **Voľba:** Pri zásobe 5 a menej sa upozorní na vodu, jedlo, zdravotnícky materiál a palivo. Pri nulovej vode alebo jedle sa navyše vypíše, že tím slabne.
- **Prečo:** Zadanie uvádza vodu a zdravotnícky materiál („Zásoby vody jsou téměř vyčerpány“). Jedlo a palivo pribudli kvôli konzistencii.

## R29: Po každej akcii sa terminál vymaže (2026-11-22, požiadavka Michala)

- **Problém:** Výpisy sa hromadili pod sebou a aktuálny stav sa strácal v dlhom texte.
- **Možnosti:** (a) mazať na začiatku každého ťahu, (b) mazať hneď po voľbe v hlavnom menu, (c) po každej akcii čakať na Enter a potom mazať.
- **Voľba:** (b). Funkcia `clear_screen` v `main.c` sa volá po štarte a po každej voľbe v hlavnom menu. Nová obrazovka ukáže výsledok akcie (aj dialógy, napr. preživší alebo zosuv), pod ním aktuálny stav a menu. Na Windows sa volá `system("cls")`, inde ANSI sekvencia `\033[H\033[2J\033[3J` (to isté, čo robí príkaz `clear`).
- **Prečo:** Pri (a) by výsledok akcie zmizol skôr, než si ho hráč prečíta. Pri (c) by sa menil vstup (Enter navyše) a všetky testovacie vstupy. ANSI sekvencia je obyčajný text, takže hra zostáva v čistom C99. Klasický `cmd` na starších Windows ju nepozná, preto tam ide `cls`. Pri presmerovaní výstupu do súboru (testy, bot) sa sekvencia zapíše do súboru, ale testom ani botovi neprekáža.

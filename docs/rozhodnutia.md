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

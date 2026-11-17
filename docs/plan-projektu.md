# Plán projektu – Záchranná výprava po katastrofe

**Predmet:** seminárna práca, programovanie v jazyku C
**Obdobie:** 2. 11. – 27. 12. 2026 (8 týždňov)
**Tím:** Michal (vedúci tímu), Kryštof, Ondrej, Matej

---

## 1. Cieľ projektu

Napísať textovú simuláciu v C, v ktorej hráč vedie záchranný tím do oblasti po zemetrasení. Hráč sa pohybuje po náhodne vygenerovanej mape, zachraňuje preživších, hospodári so zásobami a vozidlom, reaguje na náhodné udalosti a snaží sa vrátiť na základňu.

Výsledkom bude:

- funkčný program, ktorý spĺňa všetky povinné funkcie zo zadania,
- jeden súbor `main.c` na odovzdanie,
- otestovaných všetkých 13 testovacích scenárov zo zadania,
- dokumentácia (`README.md`, testy, týždenné denníky).

---

## 2. Tím a roly

| Člen | Rola | Na čo sa sústredí |
|---|---|---|
| **Michal** | vedúci tímu | návrh programu, ťažšie časti (mapa, herná slučka, udalosti), kontrola kódu ostatných, vysvetľovanie |
| **Kryštof** | programátor | dáta hry (stav tímu, zásoby), výpisy, záchrana preživších |
| **Ondrej** | programátor | vstup od používateľa, náhoda a seed, spotreba zdrojov, záverečné hodnotenie |
| **Matej** | tester | testovacie scenáre, automatické testy, hľadanie chýb |

Každý člen píše vlastný kód a vlastné commity, takže v Gite je vidieť, kto na čom pracoval. Rozdelenie sa môže upraviť po dohode na týždennom stretnutí.

---

## 3. Prehľad fáz

| Týždeň | Dátum | Fáza | Výsledok na konci týždňa |
|---|---|---|---|
| 1 | 2. 11. – 8. 11. | Príprava a analýza | rozumieme zadaniu, máme nástroje a repozitár |
| 2 | 9. 11. – 15. 11. | Návrh | dohodnuté dátové štruktúry a moduly, funguje čítanie vstupu |
| 3 | 16. 11. – 22. 11. | Mapa a pohyb | dá sa chodiť po vygenerovanej mape |
| 4 | 23. 11. – 29. 11. | Zásoby a vozidlo | pohyb míňa palivo, vodu a jedlo, vozidlo sa opotrebúva |
| 5 | 30. 11. – 6. 12. | Preživší a koniec hry | dá sa zachraňovať, vyhrať aj prehrať, vypíše sa hodnotenie |
| 6 | 7. 12. – 13. 12. | Náhodné udalosti | zosuv, zemetrasenie a porucha motora s rozhodnutiami hráča |
| 7 | 14. 12. – 20. 12. | Testovanie a opravy | prechádza všetkých 13 scenárov, opravené chyby |
| 8 | 21. 12. – 27. 12. | Dokončenie a rezerva | jeden `main.c`, dokumentácia, odovzdanie |

**Milníky:**

- **M1 (15. 11.):** návrh hotový, dátové štruktúry sa už nemenia bez dohody celého tímu.
- **M2 (29. 11.):** prvá hrateľná verzia, v ktorej sa dá chodiť po mape a míňať zásoby.
- **M3 (13. 12.):** všetky povinné funkcie zo zadania sú hotové.
- **M4 (20. 12.):** všetky testy prechádzajú, program je pripravený na odovzdanie.

---

## 4. Plán po týždňoch

### Týždeň 1 – Príprava a analýza (2. 11. – 8. 11.)

| Člen | Úlohy |
|---|---|
| Všetci | prečítať zadanie, nainštalovať gcc a Git, prvý commit |
| Michal | založiť repozitár, pravidlá pre Git, návrh rozdelenia programu na časti |
| Kryštof | zo zadania vypísať všetko, čo si hra musí pamätať |
| Ondrej | zistiť, ako bezpečne načítať číslo od používateľa, a vyskúšať si `rand` a `srand` |
| Matej | prepísať 13 testovacích scenárov vlastnými slovami, spísať otázky pre učiteľa |

Podrobnosti sú v `docs/dennik/tyzden-01.md`.

### Týždeň 2 – Návrh (9. 11. – 15. 11.)

| Člen | Úlohy |
|---|---|
| Michal + Kryštof | spolu navrhnúť dátové štruktúry (tím, zásoby, vozidlo, lokácia, stav hry) do hlavičkového súboru |
| Michal | rozdeliť program na moduly (vstup, mapa, hra, udalosti, koniec hry), pripraviť prázdne súbory a preklad |
| Ondrej | funkcia na bezpečné čítanie voľby z menu, nastavenie seedu (z argumentu alebo od používateľa) |
| Matej | jednoduchý testovací rámec (makro, ktoré vypíše OK / FAIL), prvé testy pre čítanie vstupu |

### Týždeň 3 – Mapa a pohyb (16. 11. – 22. 11.)

| Člen | Úlohy |
|---|---|
| Michal | generovanie náhodnej súvislej mapy (6 až 10 lokácií, obojsmerné cesty) |
| Kryštof | výpis stavu tímu a výpis aktuálnej lokácie s dostupnými smermi |
| Ondrej | menu hry a jednoduchá herná slučka (výber smeru, ukončenie) |
| Matej | testy mapy: počet lokácií, základňa v strede, cesty obojsmerné, rovnaký seed = rovnaká mapa |

### Týždeň 4 – Zásoby a vozidlo (23. 11. – 29. 11.)

| Člen | Úlohy |
|---|---|
| Michal | presun medzi lokáciami, odmietnutie neplatného smeru, prepojenie častí dohromady |
| Kryštof | spotreba vody a jedla za krok, strata síl pri nedostatku, upozornenie na nízke zásoby |
| Ondrej | spotreba paliva a opotrebenie vozidla podľa terénu a stavu miesta |
| Matej | oprava vozidla (stojí materiál, vráti 20 %), testy spotreby |

**Milník M2:** prvá hrateľná verzia.

### Týždeň 5 – Preživší a koniec hry (30. 11. – 6. 12.)

| Člen | Úlohy |
|---|---|
| Michal | vyhodnotenie konca hry (výhra, nedostatok paliva, zničené vozidlo, vyčerpaný tím, uviaznutie, limit krokov, prerušenie) |
| Kryštof | záchrana preživších (zranení stoja zdravotnícky materiál, keď nestačí, zachráni sa len časť) |
| Ondrej | záverečné hodnotenie (výsledok, zachránení, spotrebované zdroje, dĺžka výpravy, seed) |
| Matej | testy záchrany a všetkých podmienok konca hry |

### Týždeň 6 – Náhodné udalosti (7. 12. – 13. 12.)

| Člen | Úlohy |
|---|---|
| Michal | výber udalosti podľa pravdepodobnosti, ďalšie zemetrasenie (zablokovanie cesty, zhoršenie miesta) |
| Kryštof | porucha motora a rozhodnutie hráča (opraviť, ísť pešo, prerušiť) |
| Ondrej | zosuv pôdy a rozhodnutie hráča (obísť, odstrániť, vrátiť sa) |
| Matej | testy udalostí, overenie, že rovnaký seed dá rovnaký priebeh |

**Milník M3:** všetky povinné funkcie sú hotové.

### Týždeň 7 – Testovanie a opravy (14. 12. – 20. 12.)

| Člen | Úlohy |
|---|---|
| Všetci | hrať hru a zapisovať nájdené chyby, opravovať chyby vo svojich častiach |
| Michal | zlúčiť všetky moduly do jedného `main.c`, overiť preklad v gcc aj vo Visual Studiu |
| Matej | prejsť všetkých 13 scenárov zo zadania a zapísať výsledky do `docs/testy.md` |
| Kryštof + Ondrej | upraviť čísla (zásoby, spotreba), aby hra nebola príliš ľahká ani ťažká |

**Milník M4:** program je pripravený na odovzdanie.

### Týždeň 8 – Dokončenie a rezerva (21. 12. – 27. 12.)

| Člen | Úlohy |
|---|---|
| Michal | finálna kontrola kódu, odovzdanie |
| Kryštof | návod na hranie v `README.md` |
| Ondrej | návod na preklad a spustenie (gcc, Visual Studio) |
| Matej | finálny prehľad testov |

Tento týždeň je zároveň rezerva pre úlohy, ktoré sa nestihli skôr (sviatky).

---

## 5. Rozšírenia (ak zostane čas)

Nie sú povinné. Pustíme sa do nich, až keď je splnený milník M3.

1. Návrat na základňu ako voľba hráča, základňa doplní časť zásob.
2. Obmedzená kapacita vozidla, takže treba robiť viac jázd.
3. Preživší vo vozidle spotrebúvajú vodu a jedlo.
4. Väčšia mapa a miesta s funkciou (benzínka, nemocnica).

---

## 6. Ako budeme pracovať

- **Stretnutie raz týždenne** (nedeľa): čo sme urobili, čo nefungovalo, plán na ďalší týždeň.
- **Týždenný denník** v `docs/dennik/tyzden-XX.md`: úlohy, denné záznamy, zhodnotenie.
- **Git:** každý pracuje vo vlastnej vetve, do hlavnej vetvy `main` sa kód dostane cez pull request po kontrole. Hlavná vetva sa musí dať vždy preložiť.
- **Kontrola kódu:** Michal prechádza kód ostatných a vysvetľuje ťažšie časti. Michalov kód kontroluje niekto ďalší z tímu.
- **Preklad bez varovaní:** `gcc -Wall -Wextra`.

---

## 7. Riziká a ako sa im vyhneme

| Riziko | Čo s tým urobíme |
|---|---|
| Začiatočníci sa zaseknú | malé úlohy, Michal vysvetlí, otázky sa riešia hneď, nie až na stretnutí |
| Dátové štruktúry sa budú často meniť a rozbijú cudzí kód | po milníku M1 sa menia len po dohode celého tímu |
| Konflikty v Gite | vlastné vetvy, malé a časté commity, každý píše vo svojich súboroch |
| Úloha trvá dlhšie, ako sme čakali | týždeň 8 je rezerva, rozšírenia sú až na konci |
| Chyby sa nájdu až na konci | Matej píše testy každý týždeň, nie až v týždni 7 |

# Zmeny

## [0.2.0] – 2026-11-22 – zjednodušenie (R30)

### Zmenené
- 15 modulov zlúčených do 6 (`utils`, `map`, `team`, `display`, `survivors`, `events`) + `main.c`. Vlastníctvo je po funkciách, značka `@TASK meno tyzden funkcia`.
- Akcia s otázkou na hráča je jedna funkcia (R24). Testy odpovedajú cez `set_input`.
- Zemetrasenie nezablokuje cestu, ktorá by odrezala miesto; ak sa nedá zablokovať nič, vždy zhorší miesto (R21). Opravuje okamžitú prehru po zemetrasení.
- Vozidlo na 0 % je iba nepojazdné (chôdza pešo), nie dôvod prehry. „Došlo palivo“ je súčasťou „tím nemôže pokračovať“ (R19).
- Testy: 5 programov, 61 kontrol, bez spúšťania celej hry. Ručné scenáre v `docs/testy.md`.
- Karty úloh: 18 kariet, 25 úloh.
- `tools/make_skeleton.py --keep-weeks` sa riadi týždňom pri každej úlohe.

### Odstránené
- Odstraňovanie prekážky na zablokovanej ceste (R22), samostatné prehry „zničené vozidlo“ a „došlo palivo“.

## [0.1.1] – 2026-11-22

### Zmenené
- Po každej voľbe v hlavnom menu sa terminál vymaže, stav je vždy na čistej obrazovke (R29).

## [0.1.0] – 2026-11-17 – referenčná implementácia v1

### Pridané
- Celá hra podľa zadania: náhodná súvislá mapa 5×5 (6 – 10 miest), pohyb vozidlom aj pešo, palivo a opotrebenie podľa terénu a stavu, voda, jedlo, sily tímu, nebezpečné miesta (požiar, zosuv, poškodená cesta), záchrana preživších, oprava vozidla, náhodné udalosti (zosuv pôdy, zemetrasenie, porucha motora), zablokované cesty, koniec hry (úspech, prerušenie, vyčerpanie, palivo, uviaznutie, zničené vozidlo, časový limit), záverečné hodnotenie, seed.
- Odolné čítanie vstupu (`fgets` + `strtol`, EOF).
- Vlastný testovací rámec a 180 kontrol vrátane 13 scenárov zo zadania a seedu a vstupu pre každý dosiahnuteľný koniec hry.
- `tools/make_skeleton.py` (kostra pre tím), `tools/bot.py` (meranie vyváženia).
- Dokumentácia: architektúra, rozhodnutia, testy, vyváženie, rozšírenia, karty úloh.

### Odložené (R1)
- `merge_single.py` (odovzdáva sa celý priečinok, R5), GitHub CI, `build.bat`, bot v C.

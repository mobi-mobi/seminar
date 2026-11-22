# Zmeny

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

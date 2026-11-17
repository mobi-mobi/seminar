# Michal – príprava na obhajobu

Michalove časti sú v kostre hotové. Treba ich vedieť vysvetliť rovnako ako ostatní svoje. Odpovede sú v `docs/rozhodnutia.md` (číslo R) a v kóde.

## Mapa (`src/map.c`)

1. Ako sa generuje mapa a prečo je vždy súvislá? (R9)
2. Prečo sa najprv spíšu všetci kandidáti a až potom sa vyberá? Čo by sa stalo pri „skúšaj, kým sa netrafíš“?
3. Ako sa ustráži hranica mriežky 5 × 5? (`neighbor_cell`)
4. Ako vzniknú slučky a prečo sa pri nich kontroluje iba východ a juh?
5. Ako sa zaručí, že preživší sú aspoň na dvoch miestach, a prečo tá slučka vždy skončí?
6. Ako `map_is_connected` zistí súvislosť? Prečo pole ako fronta?

## Herná slučka a presun (`src/main.c`, `src/movement.c`)

1. Opíš jeden ťah od výpisu po kontrolu konca hry. (`docs/architektura.md`, časť 6)
2. Prečo je logika presunu v `movement.c` a nie v `main.c`? (R5)
3. Prečo odmietnutý presun nič nezmení? Ako to overuje test scenára 3?
4. Kedy ide tím pešo a prečo sa na to hra nepýta? (R6, R17)
5. V akom poradí sa po príchode rieši nebezpečenstvo, udalosť a preživší? Prečo práve tak?
6. Čo urobí hra, keď dostane voľbu mimo menu? (R25)

## Koniec hry (`src/endgame.c`)

1. V akom poradí sa kontrolujú podmienky a prečo má úspech prednosť?
2. Ako hra rozpozná, že tím uviazol? Aký je rozdiel oproti „došlo palivo“? (R19)
3. Akú chybu našli testy vo `fuel_is_short` a ako bola opravená? (`docs/log-vyvoja.md`, fáza 4)
4. Prečo sa zničené vozidlo a časový limit v hre nedajú dosiahnuť a prečo v kóde zostali? (R11)

## Udalosti (`src/events.c`)

1. Ako sa vyberá udalosť podľa váh 40 / 25 / 35? Čo sa stane, keď je vozidlo už pokazené?
2. Prečo sú po udalosti dva presuny bez udalosti? (R10)
3. Čo všetko zmení zemetrasenie? Ako sa vyberá cesta na zablokovanie? (R21)
4. Prečo sú pravidlá zemetrasenia (`quake_…`) oddelené od výpisu (`handle_earthquake`)?

## Celý projekt

1. Prečo sa stav hry odovzdáva ako `GameState *` a nie sú globálne premenné?
2. Ako sa zaručí, že rovnaký seed a vstup dajú rovnakú hru? (R27, scenár 9)
3. Prečo je každé číslo konštanta v `rescue.h`?
4. Ako vznikla kostra pre tím a ako zabezpečila, že každý píše iba svoj súbor? (`tools/make_skeleton.py`)
5. Čo ukázal bot o vyvážení a čo by si navrhol zmeniť? (`docs/vyvazenie.md`)
6. Ako ste v tíme používali AI a ako ste overovali, že kód je správny?

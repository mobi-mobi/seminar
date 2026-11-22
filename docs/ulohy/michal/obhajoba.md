# Michal – príprava na obhajobu

Michalove časti sú v kostre hotové a treba ich vedieť vysvetliť. Odpovede sú v `docs/rozhodnutia.md` (R) a v kóde.

## Mapa a presun (`src/map.c`)

1. Ako sa generuje mapa a prečo je vždy súvislá? (R9)
2. Prečo sa najprv spíšu všetky voľné políčka a až potom sa vyberá? Čo by sa stalo pri „skúšaj, kým sa netrafíš“?
3. Ako sa ustráži hranica mriežky 5 × 5? (`neighbor_cell`)
4. Ako vzniknú slučky a prečo sa pri nich kontroluje iba východ a juh?
5. Ako `map_is_connected` zistí súvislosť? Prečo pole ako fronta?
6. Kedy `move_team` nič nezmení? Kedy ide tím pešo? (R6, scenáre 3 a 8)

## Herná slučka (`src/main.c`)

1. Opíš jeden ťah od výpisu po kontrolu konca hry.
2. Prečo sa obrazovka maže hneď po voľbe a nie na začiatku ťahu? (R29)
3. Prečo je `GameState` lokálna premenná v `main` a funkcie dostávajú ukazovateľ?
4. Čo urobí hra, keď dostane voľbu mimo menu? (R25)

## Koniec hry (`check_game_over` v `src/team.c`)

1. V akom poradí sa kontrolujú výsledky a prečo má úspech prednosť? (R20)
2. Kedy tím nemôže pokračovať? (R19)
3. Prečo zostal časový limit, keď sa v hre nedá dosiahnuť? (R11)

## Udalosti (`run_random_event`, `earthquake` v `src/events.c`)

1. Ako sa vyberá udalosť podľa váh 40 / 25 / 35? Čo ak je motor už pokazený?
2. Prečo sú po udalosti dva presuny bez udalosti? (R10)
3. Prečo zemetrasenie nezablokuje cestu, ktorá by miesto odrezala? Akú chybu to opravilo? (R21)

## Celý projekt

1. Prečo sme z 15 modulov spravili 6? Čo sme vypustili a prečo? (R30)
2. Ako sa zaručí, že rovnaký seed a vstup dajú rovnakú hru? (R27, scenár 9)
3. Ako vznikla kostra a ako vie každý, ktoré funkcie sú jeho? (`@TASK`, `tools/make_skeleton.py`)
4. Čo ukázal bot o vyvážení a čo by si navrhol? (`docs/vyvazenie.md`)
5. Ako ste používali AI a ako ste overovali, že kód je správny?

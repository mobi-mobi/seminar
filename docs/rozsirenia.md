# Rozšírenia (neimplementované)

Rozšírenia z plánu (časť 5). Pustiť sa do nich až po milníku M3. Ku každému je návrh, ktoré moduly by sa zmenili. Dátové štruktúry sú navrhnuté tak, aby sa dali doplniť bez prerábania.

## 1. Návrat na základňu ako voľba, doplnenie zásob

Rieši aj hlavný problém vyváženia: dnes hra končí pri každom príchode na základňu (`docs/vyvazenie.md`).

| Modul | Zmena |
|---|---|
| `rescue.h` | konštanty `BASE_REFILL_WATER`, `BASE_REFILL_FOOD`, `BASE_REFILL_FUEL`; do `GameState` počítadlá spotreby (`fuel_used` …) a počet jázd |
| `team.c` (`check_game_over`) | úspech iba keď hráč na základni zvolí „ukončiť výpravu“ |
| `display.c` (`menu_main`) | na základni ďalšia voľba „ukončiť výpravu“ |
| `team.c` | funkcia `refill_at_base` |
| `display.c` (`print_summary`) | spotrebu počítať z počítadiel, nie ako „začiatok − zostatok“ (R23) |
| `main.c` | pri príchode na základňu ponúknuť doplnenie a ukončenie |

## 2. Obmedzená kapacita vozidla

| Modul | Zmena |
|---|---|
| `rescue.h` | `VEHICLE_CAPACITY`, do `Vehicle` pole `passengers` |
| `survivors.c` | zachrániť najviac toľko ľudí, koľko je voľných miest |
| `main.c` / `team.c` | na základni vyložiť pasažierov (`passengers` → `rescued`) |
| `display.c` | vypísať obsadenosť vozidla |

## 3. Preživší vo vozidle spotrebúvajú vodu a jedlo

Nadväzuje na rozšírenie 2.

| Modul | Zmena |
|---|---|
| `rescue.h` | `PASSENGER_WATER_PER_STEP` |
| `team.c` | v `advance_turn` odpočítať aj spotrebu pasažierov |
| `display.c` | voliteľne vypísať, koľko zásob spotrebovali preživší |

## 4. Väčšia mapa, benzínka a nemocnica

| Modul | Zmena |
|---|---|
| `rescue.h` | `MAP_SIZE 7`, `MAX_LOCATIONS 16`, nové terény alebo príznak `special` (`SPECIAL_GAS_STATION`, `SPECIAL_HOSPITAL`) |
| `map.c` | umiestniť špeciálne miesta (každé raz, nie na základňu); viac názvov v tabuľke |
| `map.c` (`move_team`) | pri príchode: benzínka doplní palivo, nemocnica zdravotnícky materiál |
| `display.c` | názvy nových miest (`print_location`) |
| `tests/test_map.c` | overiť počet a polohu špeciálnych miest |

Generovanie mapy (R9) funguje pre ľubovoľnú veľkosť mriežky, mení sa iba `MAP_SIZE` a `MAX_LOCATIONS`.

## 5. Odstránenie zablokovanej cesty

Vo verzii 1 sa dala cesta zablokovaná zemetrasením odstrániť (R22). Návrat: v `map.c` (`move_team`) pri zablokovanej ceste ponúknuť odstránenie s pravidlami ako pri zosuve (`events.c`).

## Ďalšie nápady zo zadania (voliteľné funkcie)

- **mapa v ASCII:** nová funkcia v `display.c`, ktorá vypíše mriežku `grid` (napr. `[Z]`, `[?]` pre nenavštívené miesta, `-` a `|` pre cesty). Potrebuje do `Location` príznak `visited`.
- **rôzne obtiažnosti:** sada štartových konštánt podľa voľby na začiatku (`main.c`, `init_game`).
- **počasie:** nová udalosť v `events.c` (dážď zvýši spotrebu paliva na pár krokov). Potrebuje počítadlo v `GameState`.

#!/usr/bin/env python3
"""
Subor:     bot.py
Ucel:      automaticke hranie hry pre 1000 seedov a statistiky vyvazenia
Vlastnik:  Michal
Tyzden:    7

Bot hra skutocnu hru (./rescue SEED) cez menu, ako clovek: cita vystup
a odpoveda cislami. Dve strategie:
  nahodna  - v kazdom menu nahodna volba,
  rozumna  - pomaha prezivsim, opravuje, obchadza zosuvy, po zachrane
             sa vracia na zakladnu po znamej mape, inak objavuje nove miesta,
  dokladna - ako rozumna, ale objavuje celu mapu a vracia sa, az ked
             je vsetko prejdene alebo dochadza voda.

Pouzitie (z korena projektu, po `make`):
  python3 tools/bot.py            1000 seedov, obe strategie
  python3 tools/bot.py --seeds 200
Konstanty hry bot nemeni, iba meria.
"""
import argparse
import random
import re
import subprocess
from collections import Counter, deque

EXE = "./rescue"


def read_until_prompt(proc):
    """Cita vystup hry, kym nepride vyzva '> ' alebo koniec programu."""
    buf = []
    while True:
        ch = proc.stdout.read(1)
        if ch == "":
            return "".join(buf), True
        buf.append(ch)
        if ch == " " and len(buf) >= 2 and buf[-2] == ">" and (len(buf) == 2 or buf[-3] == "\n"):
            return "".join(buf), False      # vyzva "> " na zaciatku riadku


class SmartBot:
    def __init__(self, thorough=False):
        self.thorough = thorough  # dokladna: objavuje, kym nie je vsetko prejdene
        self.graph = {}          # nazov miesta -> {smer: nazov suseda}
        self.visited = set()
        self.here = "Zakladna"

    def observe(self, text):
        m = re.findall(r"Nachadzate sa: (.+?) \(", text)
        if m:
            self.here = m[-1]
        elif "Nachadzate sa na zakladni" in text:
            self.here = "Zakladna"
        self.visited.add(self.here)
        block = text.rsplit("Dostupne smery:", 1)
        if len(block) == 2:
            roads = {}
            for d, name, blocked in re.findall(r"  (\d) \w+\s+-> (.+?)( \(ZABLOKOVANE\))?\n", block[1]):
                roads[int(d)] = (name, bool(blocked))
            self.graph[self.here] = roads

    def path_step(self, target):
        """Prvy smer najkratsej znamej cesty k cielu (prehladavanie do sirky)."""
        queue = deque([(self.here, None)])
        seen = {self.here}
        while queue:
            node, first = queue.popleft()
            if node == target:
                return first
            for d, (name, blocked) in self.graph.get(node, {}).items():
                if not blocked and name not in seen:
                    seen.add(name)
                    queue.append((name, first if first else d))
        return None

    def main_choice(self, text):
        status = re.findall(r"Palivo: (\d+) \| Voda: (\d+).*?\n.*?Sily timu: (\d+) %.*?Zachraneni: (\d+)",
                            text, re.S)
        water, rescued = (int(status[-1][1]), int(status[-1][3])) if status else (20, 0)
        if "PORUCHA MOTORA" in text.rsplit("Stav vypravy", 1)[-1]:
            kit = re.findall(r"Opravarensky material: (\d+)", text)
            if kit and int(kit[-1]) >= 3:
                return 5
        roads = self.graph.get(self.here, {})
        fresh = [d for d, (n, b) in roads.items() if not b and n not in self.visited]
        known_unvisited = any(n not in self.visited for r in self.graph.values() for n, b in r.values())
        go_home = water <= 7 if self.thorough else (rescued > 0 or water <= 6)
        if self.thorough and rescued > 0 and not known_unvisited:
            go_home = True
        if go_home:
            step = self.path_step("Zakladna")
            if step:
                return step
        free = [d for d, (n, b) in roads.items() if not b]
        if fresh:
            return random.choice(fresh)
        if free:
            return random.choice(free)
        return random.choice(list(roads)) if roads else 6

    def answer(self, text):
        self.observe(text)
        tail = text.rsplit("Co urobite?", 1)[-1] if "Co urobite?" in text else text[-400:]
        if "poskytnut pomoc" in tail:
            return 1
        if "prekazku obist" in tail:
            return 3 if "NEDOSTUPNE" in tail else 1
        if "pokusit sa vozidlo opravit" in tail:
            return 1 if "Mate 0 " not in text[-300:] else 2
        if "prekazku odstranit (" in tail:
            return 1
        if "Neplatna volba" in text[-80:] or "Obist sa neda" in text[-120:]:
            return 3
        return self.main_choice(text)


def random_answer(text):
    tail = text[-500:]
    if "6 - prerusit vypravu" in tail:
        return random.randint(1, 5)        # nahodny hrac neprerusuje
    if "3 - " in tail:
        return random.randint(1, 3)
    return random.randint(1, 2)


def play(seed, strategy):
    random.seed(seed * 7 + len(strategy))
    proc = subprocess.Popen([EXE, str(seed)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            text=True, bufsize=0)
    bot = SmartBot(thorough=(strategy == "dokladna"))
    log = []
    while True:
        text, ended = read_until_prompt(proc)
        log.append(text)
        if ended:
            break
        full = "".join(log[-3:])
        choice = random_answer(full) if strategy == "nahodna" else bot.answer(full)
        try:
            proc.stdin.write(f"{choice}\n")
        except BrokenPipeError:
            break
    proc.wait()
    out = "".join(log)
    result = re.search(r"Vysledok: (\w+)", out).group(1)
    reason = re.search(r"Dovod: (.*)", out).group(1)
    steps = int(re.search(r"Pocet krokov: (\d+)", out).group(1))
    rescued = int(re.search(r"Zachraneni: (\d+) z (\d+)", out).group(1))
    percent = int(re.search(r"Zachraneni: \d+ z \d+ \((\d+) %\)", out).group(1))
    events = int(re.search(r"Nahodne udalosti: (\d+)", out).group(1))
    return result, reason, steps, rescued, events, percent


def report(strategy, results):
    n = len(results)
    wins = sum(1 for r in results if r[0] == "USPECH")
    print(f"\n### Strategia: {strategy} ({n} hier)\n")
    print(f"- vyhry: {wins} ({100 * wins / n:.1f} %)")
    print(f"- priemerna dlzka hry: {sum(r[2] for r in results) / n:.1f} krokov")
    print(f"- priemerne zachranenych: {sum(r[3] for r in results) / n:.2f} "
          f"({sum(r[5] for r in results) / n:.0f} % ludi na mape)")
    print(f"- priemerne nahodnych udalosti: {sum(r[4] for r in results) / n:.2f}")
    print("- dovody konca:")
    for reason, count in Counter(r[1] for r in results).most_common():
        print(f"  - {count:4d} x {reason}")


def main():
    parser = argparse.ArgumentParser(description="Bot na meranie vyvazenia hry.")
    parser.add_argument("--seeds", type=int, default=1000)
    args = parser.parse_args()
    for strategy in ("nahodna", "rozumna", "dokladna"):
        results = [play(seed, strategy) for seed in range(1, args.seeds + 1)]
        report(strategy, results)


if __name__ == "__main__":
    main()

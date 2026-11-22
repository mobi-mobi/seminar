#!/usr/bin/env python3
"""
Subor:     make_skeleton.py
Ucel:      z referencnej implementacie vyrobi kostru pre timovy repozitar
Vlastnik:  Michal
Tyzden:    7

Skopiruje projekt do priecinka skeleton/ a tela funkcii medzi
/* @BEGIN */ a /* @END */ nahradi stubom, ktory sa prelozi:
  - void funkcia nic nespravi,
  - const char * vrati "?",
  - ostatne vratia 0.
Kazdy parameter dostane (void)meno;, aby -Wextra nehlasil nepouzity parameter.

Pouzitie (z korena projektu):
  python3 tools/make_skeleton.py                 vsetky ulohy ako stuby
  python3 tools/make_skeleton.py --keep-weeks 2  ulohy z tyzdna 1-2 zostanu hotove
Znacka ulohy: /* @TASK meno tyzden funkcia: popis */
  python3 tools/make_skeleton.py --no-check      bez skusobneho prekladu

Iba standardna kniznica Pythonu 3.
"""
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "skeleton"

# co sa kopiruje do kostry (relativne ku korenu projektu)
COPY_DIRS = ["src", "tests", "tools", "docs"]
COPY_FILES = ["Makefile", "README.md", "CHANGELOG.md", ".gitignore"]
# co do timoveho repozitara nepatri
SKIP_NAMES = {"out", "__pycache__", "skeleton", "log-vyvoja.md", "prompt-claude-code.md", "vstup.tmp"}
SKIP_SUFFIXES = {".o", ".exe", ".obj"}

TASK_RE = re.compile(
    r"/\* @TASK (?P<owner>\w+) (?P<week>\d+) (?P<name>\w+): (?P<desc>.*?) \*/\n"
    r"(?P<signature>[^{]*?)\{\n"
    r"(?P<indent>[ \t]*)/\* @BEGIN \*/\n"
    r"(?P<body>.*?)"
    r"[ \t]*/\* @END \*/",
    re.S,
)


def param_names(signature):
    """Z 'int f(const Location *loc, int x)' vrati ['loc', 'x']."""
    inside = signature[signature.index("(") + 1: signature.rindex(")")].strip()
    if inside in ("", "void"):
        return []
    names = []
    for part in inside.split(","):
        part = part.strip().replace("[]", "")
        names.append(re.findall(r"\w+", part)[-1])
    return names


def stub_return(signature, name):
    """Prikaz return podla navratoveho typu funkcie."""
    ret_type = signature[: signature.index(name + "(")].replace("static", "").strip()
    if ret_type == "void":
        return None
    if "char" in ret_type and "*" in ret_type:
        return 'return "?";'
    return "return 0;"


def make_stub(match):
    sig = " ".join(match.group("signature").split())
    name = match.group("name")
    ind = match.group("indent")
    lines = [f"{ind}/* TODO ({match.group('owner')}): {match.group('desc')}",
             f"{ind} * Karta ulohy: docs/ulohy/{match.group('owner')}/ */"]
    for p in param_names(sig):
        lines.append(f"{ind}(void){p};")
    ret = stub_return(sig, name)
    if ret:
        lines.append(f"{ind}{ret}")
    body = "\n".join(lines) + "\n"
    text = match.group(0)
    return text.replace(match.group("body"), body, 1)


def stub_file(path, keep_weeks):
    """Nahradi stubmi ulohy zo suboru. Ulohy z tyzdna <= keep_weeks necha hotove."""
    text = path.read_text(encoding="utf-8")
    if text.count("/* @TASK ") != len(TASK_RE.findall(text)):
        sys.exit(f"CHYBA: v {path} nesedia znacky @TASK / @BEGIN / @END")
    stubbed = 0
    def replace(match):
        nonlocal stubbed
        if int(match.group("week")) <= keep_weeks:
            return match.group(0)
        stubbed += 1
        return make_stub(match)
    path.write_text(TASK_RE.sub(replace, text), encoding="utf-8")
    return stubbed


def ignore(_dir, names):
    return [n for n in names if n in SKIP_NAMES or Path(n).suffix in SKIP_SUFFIXES
            or (n.startswith("test_") and "." not in n)]


def copy_project():
    if OUT.exists():
        shutil.rmtree(OUT)
    OUT.mkdir()
    for d in COPY_DIRS:
        if (ROOT / d).exists():
            shutil.copytree(ROOT / d, OUT / d, ignore=ignore)
    for f in COPY_FILES:
        if (ROOT / f).exists():
            shutil.copy2(ROOT / f, OUT / f)
    dennik = OUT / "docs" / "dennik"
    if dennik.exists():
        shutil.rmtree(dennik)          # denniky si tim vedie vo svojom repozitari


def check_skeleton():
    """Kostra sa musi prelozit bez varovani a hra sa musi spustit a skoncit."""
    sources = sorted(str(p) for p in (OUT / "src").glob("*.c"))
    exe = OUT / "rescue"
    cmd = ["gcc", "-std=c99", "-Wall", "-Wextra", "-pedantic", "-Werror",
           "-o", str(exe)] + sources
    try:
        subprocess.run(cmd, check=True)
    except FileNotFoundError:
        print("gcc nie je k dispozicii, kontrola prekladu sa preskocila")
        return
    except subprocess.CalledProcessError:
        sys.exit("CHYBA: kostra sa neprelozila bez varovani")
    run = subprocess.run([str(exe), "1"], input="", capture_output=True,
                         text=True, timeout=10)
    exe.unlink()
    if run.returncode != 0:
        sys.exit("CHYBA: hra v kostre neskoncila spravne")
    for test in sorted((OUT / "tests").glob("test_*.c")):
        if test.name == "test_helpers.c":
            continue
        cmd = ["gcc", "-std=c99", "-Wall", "-Wextra", "-pedantic", "-Werror",
               "-fsyntax-only", "-I" + str(OUT / "src"), str(test)]
        if subprocess.run(cmd).returncode != 0:
            sys.exit(f"CHYBA: test {test.name} sa v kostre neprelozi bez varovani")
    print("Kontrola: kostra aj testy sa prelozia bez varovani, hra sa spusti a skonci.")


def main():
    parser = argparse.ArgumentParser(description="Vyrobi kostru projektu do skeleton/.")
    parser.add_argument("--keep-weeks", type=int, default=0,
                        help="ulohy z tyzdna <= N nechat hotove")
    parser.add_argument("--no-check", action="store_true",
                        help="nekontrolovat preklad kostry")
    args = parser.parse_args()

    copy_project()
    total = 0
    paths = sorted((OUT / "src").glob("*.c")) + sorted((OUT / "tests").glob("*.c"))
    for path in paths:
        count = stub_file(path, args.keep_weeks)
        if count:
            print(f"{path.relative_to(OUT)}: {count} funkcii nahradenych stubom")
        total += count
    print(f"Spolu {total} uloh. Kostra je v {OUT.relative_to(ROOT)}/")
    if not args.no_check:
        check_skeleton()


if __name__ == "__main__":
    main()

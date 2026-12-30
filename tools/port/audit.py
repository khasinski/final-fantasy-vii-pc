#!/usr/bin/env python3
"""audit.py [-j N] [path filter...]: compile every source for a 64-bit host and sum up what fails.

Only checks syntax and types, so it needs no build directory. build/audit.log has all messages.
"""
import argparse
import re
import subprocess
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FLAGS = ("-std=gnu11 -funsigned-char -fsyntax-only -fcommon -fgnu89-inline -ferror-limit=0 -fno-strict-aliasing -fwrapv -fno-builtin -Wno-everything "
         "-D__psyz -DVERSION_PREVIEWS -DRETAIL_USA "
         "-Werror=pointer-to-int-cast -Werror=int-to-pointer-cast -Werror=int-conversion "
         "-Werror=implicit-function-declaration -Werror=incompatible-pointer-types -Werror=return-type -Werror=shift-count-overflow "
         "-Iinclude/PREVIEWS -Iinclude -isystem third_party/psyz/psyz/include").split()

ap = argparse.ArgumentParser()
ap.add_argument("-j", type=int, default=6)
ap.add_argument("filter", nargs="*")
a = ap.parse_args()
units = sorted({l for l in (ROOT / "src/modules.txt").read_text().splitlines() if l.endswith(".c")})
units = [u for u in units if not a.filter or any(f in u for f in a.filter)]


def check(unit):
    r = subprocess.run(["clang", *FLAGS, unit], cwd=ROOT, capture_output=True, text=True)
    return unit, r.stderr


with ThreadPoolExecutor(a.j) as pool:
    results = list(pool.map(check, units))
kinds, places, failed = Counter(), Counter(), 0
for unit, text in results:
    errors = set(re.findall(r"^(\S+?):(\d+):\d+: (?:fatal )?error: (.*)$", text, re.M))
    failed += bool(errors)
    for file, line, message in errors:
        kinds[re.sub(r"'[^']*'", "'…'", message)] += 1
        places[f"{file}:{line}: {message}"] += 1
(ROOT / "build").mkdir(exist_ok=True)
(ROOT / "build/audit.log").write_text("\n".join(t for _, t in results if t))
print(f"{len(units) - failed} of {len(units)} units compile")
for message, n in kinds.most_common(25):
    print(f"{n:6} {message}")
print("\nin most units:")
for place, n in places.most_common(40):
    print(f"{n:6} {place}")

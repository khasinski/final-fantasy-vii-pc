#!/usr/bin/env python3
"""sizes.py: variables that are smaller than the memory which the PS1 had for them.

Some arrays are declared with fewer elements than the game uses, and some neighbours are used as one block. On the PS1
the memory behind them made up for it. This compares the size of each variable with the distance to the next symbol.
Needs build/symbols.json and tools/port/data/ps1_symbols.json.gz. Writes build/sizes.txt.
"""
import gzip
import json
import re
import subprocess
from bisect import bisect_right
from concurrent.futures import ThreadPoolExecutor

from objects import ROOT, modules

FLAGS = ("-target i386-unknown-linux-gnu -std=gnu11 -fcommon -fgnu89-inline -ffreestanding -fno-builtin -w -S -o - "
         "-D__psyz -DVERSION_PREVIEWS -DRETAIL_USA -Iinclude/PREVIEWS -Iinclude -isystem third_party/psyz/psyz/include "
         "-isystem build/mips").split()
symbols = json.loads((ROOT / "build/symbols.json").read_text())
ps1 = json.loads(gzip.decompress((ROOT / "tools/port/data/ps1_symbols.json.gz").read_bytes()))
owners = json.loads((ROOT / "build/owners.json").read_text())


def sizes(unit):
    r = subprocess.run(["clang", *FLAGS, unit], cwd=ROOT, capture_output=True, text=True)
    found = {m[1]: int(m[2], 0) for m in re.finditer(r"\.comm\s+(\w+),(\d+)", r.stdout)}
    found.update({m[1]: int(m[2], 0) for m in re.finditer(r"\.size\s+(\w+), (\d+)", r.stdout)})
    return found


table = modules()
units = sorted({u for us in table.values() for u in us if u.endswith(".c")})
with ThreadPoolExecutor(6) as pool:
    size_of = dict(zip(units, pool.map(sizes, units)))
lines = []
for module, us in table.items():
    size = {}
    for u in us:
        for n, s in size_of[u].items():
            size[n] = max(s, size.get(n, 0))
    addresses = sorted({v[0] for v in ps1[module].values()})
    for name, s in size.items():
        if name not in ps1[module] or name in symbols[module]["defined"] and not name.startswith("g_"):
            continue
        if module != "main" and module not in owners.get(name, [module]):
            continue
        a = ps1[module][name][0]
        i = bisect_right(addresses, a)
        gap = addresses[i] - a if i < len(addresses) else 0
        if gap >= s + 16 and gap > s * 1.25:
            lines.append((gap - s, f"{module} {name} at {a:08X}: {s:X} of {gap:X}"))
lines.sort(reverse=True)
(ROOT / "build/sizes.txt").write_text("\n".join(l for _, l in lines) + "\n")
print(len(lines), "variables")

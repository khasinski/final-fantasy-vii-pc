#!/usr/bin/env python3
"""gen_overlays.py <decomp checkout>: src/overlays/<module>.inc, what the host has to know about each module.

OVERLAY(name, address, size, crc32)   how the unpacked file is recognized
ENTRY(address, function)              where BATTLE and MAIN jump into it
DISC_ASSET(offset, name, size)        tables that the file on the disc fills, from src/assets
STATE(name, size)                     variables that its sources only declare without a value

And src/overlays/entries.inc, the names that callers have for the addresses:
OVERLAY_ENTRY(name, address)
"""
import gzip
import json
import re
import subprocess
import sys
import zlib
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from objects import ROOT, modules

D = Path(sys.argv[1]).resolve()
info = json.loads((D / "build/USA/disc.json").read_text())["modules"]
symbols = json.loads((ROOT / "build/symbols.json").read_text())
missing = json.loads((ROOT / "build/missing.json").read_text())
ps1 = json.loads(gzip.decompress((ROOT / "tools/port/data/ps1_symbols.json.gz").read_bytes()))
# Disc 3 has a module that the build of disc 1 does not know: origin, size and crc32 of SNOVA/LASBOSS3.BIN.
LAST_DISC = {"magic_lasboss3": (0x801B0000, 313116, 0xC6A05CB5)}
table = modules()
FLAGS = ("-target aarch64-unknown-linux-gnu -std=gnu11 -fcommon -fgnu89-inline -ffreestanding -fno-builtin -w -S -o - "
         "-D__psyz -DVERSION_PREVIEWS -DRETAIL_USA -Iinclude/PREVIEWS -Iinclude -isystem third_party/psyz/psyz/include "
         "-isystem build/mips").split()
# Tables inside of MAIN that only the overlays name.
SIZES = {"g_RandomTableStep": 1, "g_SubSinCos": 0x4000, "g_SubAtan": 1025 * 2}
owners = json.loads((ROOT / "build/owners.json").read_text())
assets = {}
for p in (ROOT / "src/assets").glob("*.inc"):
    assets[p.stem] = [(int(a, 16), n) for a, n in re.findall(r"DISC_ASSET\((0x\w+), (\w+)\)", p.read_text())]


def sizes(unit):
    r = subprocess.run(["clang", *FLAGS, unit], cwd=ROOT, capture_output=True, text=True)
    found = {m[1]: int(m[2], 0) for m in re.finditer(r"\.comm\s+(\w+),(\d+)", r.stdout)}
    found.update({m[1]: int(m[2], 0) for m in re.finditer(r"\.size\s+(\w+), (\d+)", r.stdout)})
    return found, re.findall(r"error: .*", r.stderr)


wanted = defaultdict(set)  # unit -> names
for module, rows in assets.items():
    for _, name in rows:
        unit = symbols[module]["defined"].get(name)
        for u in [unit] if unit else table[module]:
            wanted[u].add(name)
with ThreadPoolExecutor(6) as pool:
    size_of = dict(zip(wanted, pool.map(sizes, wanted)))
entries = {n: ps1[ms[0]][n][0] for n, ms in missing.items() if n.startswith(("MAGIC_", "MINI_"))}
out = ROOT / "src/overlays"
out.mkdir(exist_ok=True)
for module in table:
    if module in LAST_DISC:
        origin, length, crc = LAST_DISC[module]
    else:
        image = b"" if module == "main" else (D / f"build/USA/link/{module}/module.bin").read_bytes()
        origin, length, crc = info[module]["origin"], len(image), zlib.crc32(image)
    lines = [f"// {module}: written by tools/port/gen_overlays.py."]
    lines.append(f"OVERLAY({module}, 0x{origin:08X}, 0x{length:X}, 0x{crc:08X})")
    at = defaultdict(list)
    for n, v in ps1[module].items():
        if n in symbols[module]["defined"] and v[2] in "TtW":
            at[v[0]].append(n)
    window = {a for n, a in entries.items() if (n.startswith("MAGIC_")) == module.startswith("magic_")}
    for a in sorted(window & set(at)):
        lines.append(f"ENTRY(0x{a:08X}, {at[a][0]})")
    for offset, name in sorted(assets.get(module, [])):
        unit = symbols[module]["defined"].get(name)
        found = [SIZES[name]] if name in SIZES else [size_of[u][0][name] for u in ([unit] if unit else table[module]) if name in size_of[u][0]]
        if not found:
            print(f"{module}: no size of {name}: {size_of[unit][1][:2] if unit else table[module]}")
            continue
        size = max(found)
        if offset + size > length and module != "main":
            print(f"{module}: {name}: {size} bytes at {offset:x} of {length:x}")
            size = length - offset
        lines.append(f"DISC_ASSET(0x{offset:05X}, {name}, 0x{size:X})")
    if module != "main":
        # Tentative definitions are not between the marks of the module, see src/host/module.c.
        for name, size in symbols[module]["common"].items():
            if module in owners.get(name, []) and name not in SIZES:
                lines.append(f"STATE({name}, 0x{size:X})")
    (out / f"{module}.inc").write_text("\n".join(lines) + "\n")
(out / "entries.inc").write_text(
    "// Addresses inside effects and minigames that BATTLE and MAIN jump to. Written by tools/port/gen_overlays.py.\n" +
    "".join(f"OVERLAY_ENTRY({n}, 0x{a:08X})\n" for n, a in sorted(entries.items())))
have = {a for p in out.glob("magic_*.inc") for a in re.findall(r"ENTRY\((0x\w+)", p.read_text())}
print(len(entries), "entries;", [n for n, a in entries.items() if n.startswith("MAGIC_") and f"0x{a:08X}" not in have])

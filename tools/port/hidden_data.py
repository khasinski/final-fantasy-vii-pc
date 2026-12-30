#!/usr/bin/env python3
"""hidden_data.py <decomp checkout>: variables that the sources only declare, but that have a value on the disc.

On the PS1 such a name was a second one for a place inside of other data, for example the number of frames in the head of
an animation. Here it would be a variable of its own that stays zero. Prints module, name, the bytes on the disc and the
data around the place. Nothing should be left but names that never matter.
"""
import bisect
import gzip
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
D = Path(sys.argv[1]).resolve()
info = json.loads((D / "build/USA/disc.json").read_text())["modules"]
symbols = json.loads((ROOT / "build/symbols.json").read_text())
ps1 = json.loads(gzip.decompress((ROOT / "tools/port/data/ps1_symbols.json.gz").read_bytes()))
images = {m: (info[m]["origin"], (D / f"build/USA/link/{m}/module.bin").read_bytes())
          for m in symbols if m in info and (D / f"build/USA/link/{m}/module.bin").exists()}
print(len(images), "modules")
for module in sorted(symbols):
    text = (ROOT / f"src/overlays/{module}.inc")
    filled = set(re.findall(r"DISC_ASSET\(\w+, (\w+)", text.read_text())) if text.exists() else set()
    for name, size in symbols[module]["common"].items():
        place = ps1.get(module, {}).get(name)
        if not place or name in filled:
            continue
        for home in (module, "battle" if module.startswith(("magic_", "batini", "batres")) else module, "main"):
            if home not in images:
                continue
            origin, image = images[home]
            offset = place[0] - origin
            if not 0 <= offset < len(image):
                continue
            value = image[offset:offset + max(size, 1)]
            if any(value):
                near = sorted((v[0], n) for n, v in ps1[home].items() if v[0] < place[0] and n != name)
                a, n = near[bisect.bisect_right(near, (place[0], "")) - 1]
                owned = name in symbols[home]["defined"]
                if not owned:
                    print(f"{module} {name} ({size}) in {home}: {value[:16].hex()} at {n} + {place[0] - a}")
            break

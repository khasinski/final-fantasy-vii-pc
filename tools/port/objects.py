#!/usr/bin/env python3
"""objects.py [-j N]: compile every unit of every module and list the symbols each module defines and needs.

Writes build/symbols.json: {module: {"defined": {name: file}, "common": {name: size}, "undefined": [name]}}. The names are those of the
sources: the namespaces of src/namespaces are not applied. See namespaces.py.
"""
import argparse
import json
import re
import subprocess
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FLAGS = ("-std=gnu11 -O0 -c -fno-strict-aliasing -fwrapv -w -fcommon -fgnu89-inline -D__psyz -DVERSION_PREVIEWS -DRETAIL_USA "
         "-Iinclude/PREVIEWS -Iinclude -isystem third_party/psyz/psyz/include").split()


def modules():
    table, module = {}, None
    for line in (ROOT / "src/modules.txt").read_text().splitlines():
        if line.startswith("["):
            module = table.setdefault(line[1:-1], [])
        elif line.endswith(".c"):
            module.append(line)
    return table


def symbols(unit):
    out = ROOT / "build/objects" / re.sub(r"[/.]", "_", unit[:-2])
    out = out.with_name(out.name + ".o")
    r = subprocess.run(["clang", *FLAGS, unit, "-o", out], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit(f"{unit}:\n{r.stderr}")
    names = subprocess.run(["nm", "-g", out], capture_output=True, text=True, check=True).stdout
    defined, common, undefined = set(), {}, set()
    for line in names.splitlines():
        *value, kind, name = line.split()
        name = name.removeprefix("_")
        if kind == "C":
            common[name] = int(value[0], 16)
        else:
            (undefined if kind == "U" else defined).add(name)
    return defined, common, undefined


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=6)
    a = ap.parse_args()
    (ROOT / "build/objects").mkdir(parents=True, exist_ok=True)
    table = modules()
    units = sorted({u for us in table.values() for u in us})
    with ThreadPoolExecutor(a.j) as pool:
        found = dict(zip(units, pool.map(symbols, units)))
    result = {}
    for module, us in table.items():
        defined, common, undefined, twice = {}, {}, set(), []
        for u in us:
            for name in found[u][0]:
                if name in defined:
                    twice.append(f"{name}: {defined[name]} and {u}")
                defined[name] = u
            for name, size in found[u][1].items():
                common[name] = max(size, common.get(name, 0))
            undefined |= found[u][2]
        if twice:
            print(f"{module}: defined twice: {twice[:5]} ({len(twice)})")
        result[module] = {"defined": defined, "common": {n: s for n, s in sorted(common.items()) if n not in defined},
                          "undefined": sorted(undefined - set(defined) - set(common))}
    (ROOT / "build/symbols.json").write_text(json.dumps(result))
    print(f"{len(units)} units, {len(result)} modules")

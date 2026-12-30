#!/usr/bin/env python3
"""shared_types.py: variables whose elements have another size in some sources than in others.

Modules declare the variables that they share with types of their own. These had one size on the PS1, but a pointer in
one of them makes it larger here. Prints the variables whose sizes agree with 4-byte pointers and differ on the host.
"""
import json
import re
import subprocess
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from objects import ROOT, modules

COMMON = ("-std=gnu11 -funsigned-char -fcommon -fgnu89-inline -w -D__psyz -DVERSION_PREVIEWS -DRETAIL_USA "
          "-Iinclude/PREVIEWS -Iinclude -isystem third_party/psyz/psyz/include").split()
PS1 = "-target i386-unknown-linux-gnu -ffreestanding -fno-builtin -isystem build/mips".split()
units = sorted({u for us in modules().values() for u in us if u.endswith(".c")})
NAME = re.compile(r"\b([gsD]_\w+)\b")
text = {}


def words(unit):
    r = subprocess.run(["clang", *COMMON, "-fsyntax-only", "-Xclang", "-ast-dump=json", unit], capture_output=True)
    return r


def used(unit, seen=None):
    seen = seen if seen is not None else set()
    path = ROOT / unit
    if path in seen or not path.exists():
        return set()
    seen.add(path)
    source = path.read_text(errors="replace")
    names = set(NAME.findall(source))
    for inc in re.findall(r'#include "([^"]+\.(?:c|inc))"', source):
        names |= used(str((path.parent / inc).resolve().relative_to(ROOT)), seen)
    return names


def sizes(unit):
    names = sorted(text[unit])
    with tempfile.TemporaryDirectory() as d:
        probe = Path(d) / "probe.c"

        def write(forms):
            probe.write_text(f'#include "{ROOT / unit}"\n' + "".join(f"{x}\n" for x in forms))

        flags = [*COMMON, "-ferror-limit=0"]
        element = [f"int host_size_{n} = sizeof({n}[0]);" for n in names]
        write(element)
        r = subprocess.run(["clang", *flags, "-fsyntax-only", str(probe)], cwd=ROOT, capture_output=True, text=True)
        for m in re.finditer(r"probe\.c:(\d+):\d+: error", r.stderr):
            if int(m[1]) >= 2:
                element[int(m[1]) - 2] = f"int host_size_{names[int(m[1]) - 2]} = sizeof({names[int(m[1]) - 2]});"
        write(element)
        r = subprocess.run(["clang", *flags, "-fsyntax-only", str(probe)], cwd=ROOT, capture_output=True, text=True)
        for m in re.finditer(r"probe\.c:(\d+):\d+: error", r.stderr):
            if int(m[1]) >= 2:
                element[int(m[1]) - 2] = ""
        write(element)
        found = []
        for target in ([], PS1):
            r = subprocess.run(["clang", *flags, *target, "-S", "-o", "-", str(probe)], cwd=ROOT, capture_output=True,
                               text=True)
            found.append({m[1]: int(m[2], 0) for m in re.finditer(
                r"^_?host_size_(\w+):\s*(?:;.*)?\n\s*\.long\s+(\d+)", r.stdout, re.M)})
        return unit, found[0], found[1]


users = Counter()
for u in units:
    text[u] = used(u)
    users.update(text[u])
for u in units:
    text[u] = {n for n in text[u] if users[n] > 1}
host, ps1 = defaultdict(lambda: defaultdict(list)), defaultdict(set)
with ThreadPoolExecutor(6) as pool:
    for unit, h, p in pool.map(sizes, units):
        for n, s in h.items():
            host[n][(s, p.get(n))].append(unit)
count = 0
for n, by in sorted(host.items()):
    groups = defaultdict(set)
    for (h, p) in by:
        groups[p].add(h)
    for p, hs in groups.items():
        if len(hs) > 1:
            count += 1
            print(f"{n}: {p} on the PS1;", "; ".join(f"{h} in {len(by[(h, p)])} ({by[(h, p)][0]})" for h in sorted(hs)))
print(count, "variables of", len(host))

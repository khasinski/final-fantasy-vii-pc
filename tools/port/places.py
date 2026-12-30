#!/usr/bin/env python3
"""places.py field|battle <first>[:<last>[:<step>]] ...: enters fields or battle formations of the disc one by one, presses
random buttons there and reports crashes and memory errors. Uses the build in build/$FF7_BUILD (default asan) and the disc
of FF7_DISC. JOBS is the number of games at a time, FIELDS how long each one runs."""
import os
import random
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import effects

STATES = {"field": 1, "battle": 4}
FIELDS = int(os.environ.get("FIELDS", "7000"))
OUT = effects.ROOT / "build/places"
UP, RIGHT, DOWN, LEFT, CIRCLE, CROSS = "1000", "2000", "4000", "8000", "20", "40"
BUTTONS = {"field": [CIRCLE, CIRCLE, CROSS, UP, RIGHT, DOWN, LEFT], "battle": [CIRCLE] * 6 + [DOWN, UP, CROSS]}


def run(job):
    kind, number = job
    rng = random.Random(number)
    presses, field = [], 2300
    while field < FIELDS:
        length = rng.choice([4, 8, 40]) if kind == "field" else 5
        presses += [f"{field}:{rng.choice(BUTTONS[kind])}", f"{field + length}:0"]
        field += length + rng.choice([8, 16, 30])
    env = dict(os.environ, FF7_START=f"{STATES[kind]}:{number}", FF7_PAD=effects.START + "," + ",".join(presses),
               FF7_FRAME_LIMIT=str(FIELDS), FF7_TRACE_OVERLAYS="1", FF7_BUILD=os.environ.get("FF7_BUILD", "asan"))
    log = OUT / f"{kind}_{number}.log"
    with log.open("w") as out:
        code = subprocess.run([effects.ROOT / "tools/port/run.sh", "150"], env=env, stdout=out, stderr=out).returncode
    text = log.read_text(errors="replace")
    errors = []
    for part in text.split("==ERROR: ")[1:]:
        what = re.search(r"AddressSanitizer: (\S+)", part)[1]
        frames = re.findall(r"#\d+ 0x\w+ in (\S+) (\S+:\d+)", part)[:4]
        errors.append(f"{what} " + " < ".join(f"{f} {line}" for f, line in frames) + effects.variable(text, part))
    warnings = re.findall(r"\] ((?:packet|unsupported|code|SystemError)[^\n]*)", text)
    return job, code, errors, sorted(set(warnings))


def placeholders():
    """The fields of the debug menus and of other versions: their files are one sector without a map."""
    names = re.findall(r"FIELD_MAP\((\w+)\)", (effects.ROOT / "src/retail/field/field_files.c").read_text())[1:]
    sizes = dict(re.findall(r"SIZE_FIELD_(\w+)[ =]+(\d+)", (effects.ROOT / "include/retail_files.h").read_text()))
    return {i for i, name in enumerate(names) if "2048" in (sizes.get(name + "_DAT"), sizes.get(name + "_MIM"))}


def main():
    jobs = []
    empty = placeholders() if sys.argv[1] == "field" else set()
    for spec in sys.argv[2:]:
        first, *rest = map(int, spec.split(":"))
        last, step = (rest + [first, 1][len(rest):])[:2]
        jobs += [(sys.argv[1], n) for n in range(first, last + 1, step) if n not in empty]
    OUT.mkdir(parents=True, exist_ok=True)
    seen = {}
    with ThreadPoolExecutor(int(os.environ.get("JOBS", "6"))) as pool:
        for (kind, number), code, errors, warnings in pool.map(run, jobs):
            for line in ([f"EXIT {code}"] if code and not errors else []) + errors + warnings:
                seen.setdefault(line, []).append(number)
    for line, numbers in seen.items():
        print(f"{len(numbers)}x {numbers[:8]}\n    {line[:400]}")
    print(f"{len(jobs)} places, {len(seen)} different things to look at")


if __name__ == "__main__":
    main()

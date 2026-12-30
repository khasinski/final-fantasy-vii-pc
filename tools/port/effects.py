#!/usr/bin/env python3
"""Shows effects of the battle under the address sanitizer, each in a run of its own, and lists what went wrong.

  effects.py <command>:<first>:<last>...     for example 2:0:53 for the spells; see FF7_EFFECT in src/port/main.c

FF7_DISC names the disc. FF7_BUILD chooses the build (default asan), JOBS the number of runs at a time (default 6),
FIELDS how long one may take. The logs are build/effects/<command>_<number>.log.
"""
import bisect, os, re, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "build/effects"
START = "1600:800,1610:0,1900:1000,1905:0,1950:20,1955:0"
FIELDS = os.environ.get("FIELDS", "14000")


def load_symbols(build):
    """The variables watched by guard_commons.py as (address, name, size); the first one is where the log says."""
    sizes = dict(line.split() for line in (ROOT / f"build/{build}/commons.txt").read_text().splitlines())
    found = []
    for line in subprocess.run(["nm", ROOT / f"build/{build}/final-fantasy-vii-pc"], capture_output=True,
                               text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2][1:] in sizes:
            found.append((int(parts[0], 16), parts[2][1:], int(sizes[parts[2][1:]])))
    return sorted(found), next(a for a, n, _ in found if n == next(iter(sizes)))


SYMBOLS, GUARD = load_symbols(os.environ.get("FF7_BUILD", "asan"))


def variable(text, part):
    """Which variable an access ran out of."""
    base, address = re.search(r"^guard: 0x(\w+)", text, re.M), re.search(r"use-after-poison on address 0x(\w+)", part)
    if not base or not address:
        where = re.search(r"is located (\d+ bytes \w+) global variable '(\w+)'.* of size (\d+)", part)
        return f" [{where[2]} ({where[3]}), {where[1]}]" if where else ""
    place = int(address[1], 16) - int(base[1], 16) + GUARD
    at, name, size = SYMBOLS[bisect.bisect_right(SYMBOLS, (place, chr(0x10FFFF), 0)) - 1]
    return f" [{name} ({size}), {place - at - size} bytes past it]"


def run(job):
    command, number = job
    presses = ",".join(f"{f}:20,{f + 6}:0" for f in range(2300, int(FIELDS), 40))
    env = dict(os.environ, FF7_START="4", FF7_EFFECT=f"{command}:{number}", FF7_PAD=f"{START},{presses}",
               FF7_FRAME_LIMIT=FIELDS, FF7_TRACE_OVERLAYS="1", FF7_BUILD=os.environ.get("FF7_BUILD", "asan"))
    log = OUT / f"{command}_{number}.log"
    began = time.time()
    with log.open("w") as out:
        code = subprocess.run([ROOT / "tools/port/run.sh", "100"], env=env, stdout=out, stderr=out).returncode
    text = log.read_text(errors="replace")
    shown = re.search(rf"^effect {command}:{number} (.*)", text, re.M | re.S)
    module = re.search(r"overlay (magic_\w+)", shown[1]) if shown else None
    if not shown:
        state = "NOT SHOWN"
    elif "effects done" in text:
        state = "ok"
    elif code == 0:
        state = "HANGS"
    else:
        state = f"EXIT {code}"
    errors = []
    for part in text.split("==ERROR: ")[1:]:
        kind = re.search(r"AddressSanitizer: (\S+)", part)[1]
        access = re.search(r"^((?:READ|WRITE) of size \d+)", part, re.M)
        frames = re.findall(r"#\d+ 0x\w+ in (\S+) (\S+:\d+)", part)[:4]
        errors.append(f"{kind} {access[1] if access else ''} " + " < ".join(f"{f} {l}" for f, l in frames)
                      + variable(text, part))
    warnings = sorted(set(re.findall(r"\] ((?:packet|unsupported|code)[^\n]*)", text) + re.findall(r"^(FRAME .*)", text, re.M)))
    return job, module[1] if module else "-", state, errors, warnings, time.time() - began


def main():
    jobs = []
    for spec in sys.argv[1:]:
        command, first, last = map(int, spec.split(":"))
        jobs += [(command, n) for n in range(first, last + 1)]
    OUT.mkdir(parents=True, exist_ok=True)
    bad = 0
    with ThreadPoolExecutor(int(os.environ.get("JOBS", "6"))) as pool:
        for job, module, state, errors, warnings, _ in pool.map(run, jobs):
            if state == "ok" and not errors and not warnings:
                continue
            bad += 1
            print(f"{job[0]}:{job[1]} {module} {state}")
            for line in errors[:3] + warnings[:2]:
                print("    " + line[:330])
    print(f"{len(jobs)} effects, {bad} with something to look at")


if __name__ == "__main__":
    main()

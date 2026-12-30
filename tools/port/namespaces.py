#!/usr/bin/env python3
"""namespaces.py: lets modules that shared an address on the PS1 live in one program.

Writes src/namespaces/<module>.h, which the build puts before every source of the module: names that more than one
module owns get the name of the module as a prefix. Needs build/symbols.json (objects.py) and tools/port/data/state.json.gz.
"""
import gzip
import json
from collections import defaultdict

from objects import ROOT

ALIASES = {
    "magic_antlion": {"MagicStart": "MagicStartAntlion"},
    "magic_carel": {"MagicStart": "MagicStartEnemyAttack"},
    "magic_bio": {"MagicUpdatePair": "MagicUpdateSlime"},
    "magic_graviga1": {"MagicUpdatePair": "MagicUpdateAttack"},
    "magic_biora": {"MagicAttachTarget": "MagicSpawnBiora"},
    "magic_comet": {"g_CometCraterModel": "g_MagicCraterDomeModel", "g_CometRockModel": "g_MagicRockModel"},
    "magic_cometeo": {"g_CometeoCraterModel": "g_MagicCraterDomeModel", "g_CometeoRockModel": "g_MagicRockModel"},
    "magic_energy": {"g_EnergyWhirlModel": "g_MagicWhirlModel"},
    "magic_hado": {"g_HadoWhirlModel": "g_MagicWhirlModel"},
}
MENUS = ("bginmenu chngmenu cnfgmenu eqipmenu formmenu itemmenu limtmenu mgicmenu namemenu patymenu savemenu shopmenu "
         "statmenu").split()
ORIGINS = {"magic_": 0x801B0000, "batini": 0x801B0000, "batres": 0x801B0000, **{m: 0x801D0000 for m in MENUS}}
symbols = json.loads((ROOT / "build/symbols.json").read_text())
state = json.loads(gzip.decompress((ROOT / "tools/port/data/state.json.gz").read_bytes()))
ps1 = json.loads(gzip.decompress((ROOT / "tools/port/data/ps1_symbols.json.gz").read_bytes()))
ENDS = {0x800A0000: 0x801B0000, 0x801B0000: 0x80200000, 0x801D0000: 0x80200000}
owners = defaultdict(set)
for module, info in symbols.items():
    for name in info["defined"]:
        owners[name].add(module)
    # A variable without a value belongs to the module when it lies in the memory that the module is loaded to.
    lowest = ORIGINS.get(module, next((o for p, o in ORIGINS.items() if module.startswith(p)), 0x800A0000))
    for name in info["common"]:
        address = ps1[module].get(name, [0])[0]
        if module != "main" and lowest <= address < ENDS[lowest]:
            owners[name].add(module)
for module, names in state.items():
    for name in names:
        # MAIN also uses variables that lie in the memory of a module. They are not its own.
        if module == "main" and owners[name] and ps1["main"].get(name, [0])[0] >= 0x800A0000:
            continue
        owners[name].add(module)
(ROOT / "build/owners.json").write_text(json.dumps({n: sorted(o) for n, o in owners.items()}))
out = ROOT / "src/namespaces"
out.mkdir(exist_ok=True)
total = 0
for module, info in symbols.items():
    # A module uses its own variable before that of MAIN or BATTLE.
    mine = sorted(n for n, o in owners.items() if module in o and len(o) > 1 and module != "main")
    total += len(mine)
    aliases = ALIASES.get(module, {})
    # What an effect or a menu uses of the module below it.
    below = {}
    if module.startswith(("magic_", "batini", "batres")):
        for name in {*info["common"], *info["undefined"]}:
            o = owners.get(name, set())
            if len(o) > 1 and "battle" in o and not o & {module, "main"}:
                below[name] = f"battle__{name}"
    (out / f"{module}.h").write_text(
        f"// Names of {module} that other modules have too. Written by tools/port/namespaces.py.\n" +
        "".join(f"#define {n} {module}__{n}\n" for n in mine) +
        "".join(f"#define {n} {v}\n" for n, v in sorted(below.items())) +
        "".join(f"#define {a} {n} // two names of one address in the original\n" for a, n in aliases.items()))
print(total, "names with a prefix")
known = set(owners) | {n for i in symbols.values() for n in i["common"]}
missing = defaultdict(list)
for module, info in symbols.items():
    for name in info["undefined"]:
        if name not in known:
            missing[name].append(module)
(ROOT / "build/missing.json").write_text(json.dumps(missing, indent=1))
# somebody else's name: several modules own it, this one does not and MAIN and BATTLE do not either
for module, info in symbols.items():
    for name in {*info["common"], *info["undefined"]}:
        o = owners.get(name, set())
        if len(o) > 1 and module not in o and "main" not in o and name not in ALIASES.get(module, {}):
            if name in info["common"] and name not in ps1[module]:
                continue  # only in a header
            if not ("battle" in o and module.startswith(("magic_", "bat"))):
                print("unclear:", module, name, sorted(o)[:4])

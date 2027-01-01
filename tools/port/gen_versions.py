#!/usr/bin/env python3
"""gen_versions.py <decomp checkout>: generates per-version retail_files.h and src/overlays/<VER>/*.inc.

Reads from <decomp checkout>:
  - assets/<VER>/retail_files.h
  - build/<VER>/disc.json
  - build/<VER>/link/<module>/module.bin
  - build/<VER>/link/<module>/module.elf
  - configs/retail/<VER>.json
"""
import json
import re
import shutil
import subprocess
import sys
import zlib
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from objects import ROOT, modules

VERSIONS = ["USA", "PAL", "PAL_FR", "PAL_DE", "PAL_ES", "PAL_ES_REV1", "JP", "JP_INT"]

# Disc 3 SNOVA/LASBOSS3.BIN: origin, size, crc32 (0 = match by unique size 313116 when Disc 3 wasn't dumped).
LAST_DISC = {
    "USA": (0x801B0000, 313116, 0xC6A05CB5),
    "PAL": (0x801B0000, 313116, 0xF2569A31),
    "PAL_FR": (0x801B0000, 313116, 0x00000000),
    "PAL_DE": (0x801B0000, 313116, 0x00000000),
    "PAL_ES": (0x801B0000, 313116, 0x00000000),
    "PAL_ES_REV1": (0x801B0000, 313116, 0x00000000),
    "JP_INT": (0x801B0000, 313116, 0x3F8039A4),
}

# Symbol aliases in ELF vs C source.
ELF_ALIASES = {
    "g_ReitoIceModel8": "g_MagicIceSize",
}

# Existing USA overlay metadata gives us exact asset sizes and STATE entries.
def load_usa_reference():
    ref_assets = {}
    ref_states = {}
    ref_entries = {}
    for p in (ROOT / "src/overlays").glob("*.inc"):
        if p.stem == "entries":
            continue
        text = p.read_text()
        ref_assets[p.stem] = [(name, int(size, 16)) for _, name, size in
                              re.findall(r"DISC_ASSET\((0x\w+), (\w+), (0x\w+)\)", text)]
        ref_states[p.stem] = [(name, int(size, 16)) for name, size in
                              re.findall(r"STATE\((\w+), (0x\w+)\)", text)]
        ref_entries[p.stem] = [(int(addr, 16), fn) for addr, fn in re.findall(r"ENTRY\((0x\w+), (\w+)\)", text)]
    entries_names = [name for name, _ in
                     re.findall(r"OVERLAY_ENTRY\((\w+), (0x\w+)\)",
                                (ROOT / "src/overlays/entries.inc").read_text())]
    return ref_assets, ref_states, ref_entries, entries_names


def collect_cfg_addrs(obj, out):
    if isinstance(obj, dict):
        for k, v in obj.items():
            if isinstance(v, str) and v.startswith("0x"):
                try:
                    out[k] = int(v, 16)
                except ValueError:
                    pass
            elif isinstance(v, (dict, list)):
                collect_cfg_addrs(v, out)
    elif isinstance(obj, list):
        for x in obj:
            collect_cfg_addrs(x, out)


def read_elf_syms(elf_path):
    r = subprocess.run(["nm", str(elf_path)], capture_output=True, text=True, check=True)
    syms = {}
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            addr = int(parts[0], 16)
            kind = parts[1]
            name = parts[2]
            syms[name] = (addr, kind)
    return syms


def generate_version(D, ver, table, ref_assets, ref_states, ref_entries, entries_names):
    # 1. Copy retail_files.h
    rf_src = D / f"assets/{ver}/retail_files.h"
    rf_dst = ROOT / f"include/versions/{ver}/retail_files.h"
    rf_dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(rf_src, rf_dst)

    # 2. Load disc.json and retail config JSON
    info = json.loads((D / f"build/{ver}/disc.json").read_text())["modules"]
    cfg_key = "PAL_ES" if ver == "PAL_ES_REV1" else ver
    cfg_addrs = {}
    collect_cfg_addrs(json.loads((D / f"configs/retail/{cfg_key}.json").read_text()), cfg_addrs)

    # 3. Read all module ELFs in parallel
    present_mods = [m for m in table if m in info or (m == "magic_lasboss3" and ver in LAST_DISC)]
    elf_mods = [m for m in present_mods if (D / f"build/{ver}/link/{m}/module.elf").exists()]
    with ThreadPoolExecutor(8) as pool:
        elf_syms = dict(zip(elf_mods, pool.map(
            lambda m: read_elf_syms(D / f"build/{ver}/link/{m}/module.elf"), elf_mods)))

    # Collect entry addresses for OVERLAY_ENTRY from main/battle/effect ELFs
    entry_addrs = {}
    for m in ("main", "battle"):
        for n, (addr, _) in elf_syms.get(m, {}).items():
            if n in entries_names:
                entry_addrs[n] = addr
    # Fallback: check cfg_addrs and effect ELFs
    for n in entries_names:
        if n not in entry_addrs and n in cfg_addrs:
            entry_addrs[n] = cfg_addrs[n]
    for m, syms in elf_syms.items():
        for n in entries_names:
            if n not in entry_addrs and n in syms:
                entry_addrs[n] = syms[n][0]

    # For JP, some MAGIC_* entries belong to modules that don't exist in JP; keep them with 0x801B0000 if referenced
    out = ROOT / f"src/overlays/{ver}"
    out.mkdir(parents=True, exist_ok=True)

    missing_assets = []
    for mod in present_mods:
        if mod == "magic_lasboss3":
            origin, length, crc = LAST_DISC[ver]
        else:
            image = b"" if mod == "main" else (D / f"build/{ver}/link/{mod}/module.bin").read_bytes()
            origin, length, crc = info[mod]["origin"], len(image), zlib.crc32(image)

        lines = [f"// {mod} ({ver}): written by tools/port/gen_versions.py."]
        lines.append(f"OVERLAY({mod}, 0x{origin:08X}, 0x{length:X}, 0x{crc:08X})")

        syms = elf_syms.get(mod, {})

        # ENTRY lines: only functions that are real overlay entry points for this module
        mod_entries = {}
        for ref_addr, fn in ref_entries.get(mod, []):
            if fn in syms:
                mod_entries[syms[fn][0]] = fn
            elif mod == "magic_lasboss3":
                mod_entries[ref_addr] = fn
        for a in sorted(mod_entries):
            lines.append(f"ENTRY(0x{a:08X}, {mod_entries[a]})")

        # DISC_ASSET lines
        asset_list = list(ref_assets.get(mod, []))
        if ver == "JP" and mod == "snobo2":
            # JP snobo2 uses single-character poses like snobo
            jp_skip = {
                "g_SnowCloudPoses", "g_SnowTifaPoses", "g_SnowCidPoses",
                "g_SnowCloudOffsets", "g_SnowTifaOffsets", "g_SnowCidOffsets",
                "g_SnowCloudJoints", "g_SnowTifaJoints", "g_SnowCidJoints",
            }
            asset_list = [(n, s) for n, s in asset_list if n not in jp_skip]
            # Check if JP snobo2 has g_SnowPoses / g_SnowOffsets / g_SnowBones
            for n, s in ref_assets.get("snobo", []):
                if n in ("g_SnowPoses", "g_SnowOffsets", "g_SnowBones") and n in syms:
                    asset_list.append((n, s))

        if ver == "JP" and mod == "magic_geki2":
            asset_list = [(n, s) for n, s in asset_list
                          if n not in ("g_Geki2UnusedCylinderModel", "g_Geki2ColumnModel")]
            asset_list += [
                ("g_Geki2SwirlModel1", 0xC4),
                ("g_Geki2SwirlModel2", 0x118),
                ("g_Geki2SwirlModel3", 0x114),
                ("g_Geki2SwirlModel4", 0xC4),
                ("g_Geki2ShockwaveModel", 0x1D4),
                ("g_Geki2FocusModel", 0x1F4),
            ]
        resolved_assets = []
        for name, size in asset_list:
            if ver in ("JP", "JP_INT") and mod == "main" and name == "g_BattleGilText":
                continue  # JP/JP_INT don't use g_BattleGilText
            lookup = ELF_ALIASES.get(name, name)
            addr = None
            if lookup in syms:
                addr = syms[lookup][0]
            elif mod == "main" and lookup in cfg_addrs:
                addr = cfg_addrs[lookup]
            elif mod == "magic_lasboss3":
                # Keep USA offsets for magic_lasboss3 (all versions share exact 313116 layout)
                usa_text = (ROOT / "src/overlays/magic_lasboss3.inc").read_text()
                m_off = re.search(rf"DISC_ASSET\((0x\w+), {name},", usa_text)
                if m_off:
                    resolved_assets.append((int(m_off[1], 16), name, size))
                    continue
            if addr is None:
                missing_assets.append((mod, name))
                continue
            offset = addr - origin
            if mod != "main" and offset + size > length:
                size = length - offset
            resolved_assets.append((offset, name, size))

        for offset, name, size in sorted(resolved_assets):
            lines.append(f"DISC_ASSET(0x{offset:05X}, {name}, 0x{size:X})")

        # STATE lines: only emit variables that exist in this version's ELF
        for name, size in ref_states.get(mod, []):
            if ver != "USA" and syms and name not in syms:
                continue
            lines.append(f"STATE({name}, 0x{size:X})")

        (out / f"{mod}.inc").write_text("\n".join(lines) + "\n")

    # Write entries.inc for this version (include all referenced MAGIC_/MINI_ symbols)
    entry_lines = [f"// Addresses inside effects and minigames ({ver}). Written by tools/port/gen_versions.py."]
    for n in sorted(entries_names):
        if n in entry_addrs:
            entry_lines.append(f"OVERLAY_ENTRY({n}, 0x{entry_addrs[n]:08X})")
    if ver == "JP" and "MAGIC_Lasboss2" not in entry_addrs:
        entry_lines.append("OVERLAY_ENTRY(MAGIC_Lasboss2, 0x801B0040)")
    (out / "entries.inc").write_text("\n".join(entry_lines) + "\n")

    print(f"{ver:12s}: {len(present_mods)} modules, {len(entry_addrs)} entries, {len(missing_assets)} missing assets {missing_assets[:5]}")


def main():
    D = Path(sys.argv[1]).resolve()
    table = modules()
    ref_assets, ref_states, ref_entries, entries_names = load_usa_reference()
    for ver in VERSIONS:
        generate_version(D, ver, table, ref_assets, ref_states, ref_entries, entries_names)

    # Write dispatching include/retail_files.h
    dispatch = [
        "// Dispatches to the active release's disc file table. Written by tools/port/gen_versions.py.",
        "#if defined(RETAIL_USA)",
        '#include "versions/USA/retail_files.h"',
        "#elif defined(RETAIL_PAL)",
        '#include "versions/PAL/retail_files.h"',
        "#elif defined(RETAIL_PAL_FR)",
        '#include "versions/PAL_FR/retail_files.h"',
        "#elif defined(RETAIL_PAL_DE)",
        '#include "versions/PAL_DE/retail_files.h"',
        "#elif defined(RETAIL_PAL_ES)",
        '#include "versions/PAL_ES/retail_files.h"',
        "#elif defined(RETAIL_PAL_ES_REV1)",
        '#include "versions/PAL_ES_REV1/retail_files.h"',
        "#elif defined(RETAIL_JP)",
        '#include "versions/JP/retail_files.h"',
        "#elif defined(RETAIL_JP_INT)",
        '#include "versions/JP_INT/retail_files.h"',
        "#else",
        '#error "No RETAIL_* release macro defined"',
        "#endif",
        "",
    ]
    (ROOT / "include/retail_files.h").write_text("\n".join(dispatch))


if __name__ == "__main__":
    main()

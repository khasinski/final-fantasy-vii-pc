"""USA Disc 1 field data in FieldRenderData.bg1 packet order."""

import re
import struct
from dataclasses import dataclass, replace
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
DISC = "Final Fantasy VII (USA) (Disc 1)"
DEFAULT_CUE = ROOT.parent / "ff7-demos-decomp" / "disc" / DISC / (DISC + ".cue")
FIELD = 117
# Disc 1 Midgar fields with private HD edits.
FIELDS = dict(
    enumerate(
        (
            "md1stin",
            "md1_1",
            "md1_2",
            "nrthmk",
            "nmkin_1",
            "elevtr1",
            "nmkin_2",
            "nmkin_3",
            "nmkin_4",
            "nmkin_5",
        ),
        start=116,
    )
)
FIELDS.update({
    126: "southmk1",
    127: "southmk2",
    128: "smkin_1",
    129: "smkin_2",
    130: "smkin_3",
    131: "smkin_4",
    132: "smkin_5",
    133: "md8_1",
    134: "md8_2",
    135: "md8_3",
    136: "md8_4",
    137: "md8brdg",
    138: "cargoin",
    139: "tin_1",
    140: "tin_2",
    141: "tin_3",
    142: "tin_4",
    143: "rootmap",
    144: "mds7st1",
    145: "mds7st2",
    146: "mds7st3",
    147: "mds7st32",
    148: "mds7_w1",
    149: "mds7_w2",
    150: "mds7_w3",
    151: "mds7",
    152: "mds7_im",
    153: "7min1",
    154: "mds7pb_1",
    155: "mds7pb_2",
    156: "mds7plr1",
    157: "mds7plr2",
    158: "pillar_1",
    159: "pillar_2",
    160: "pillar_3",
    161: "tunnel_1",
    162: "tunnel_2",
    163: "tunnel_3",
    164: "4sbwy_1",
    165: "4sbwy_2",
    167: "4sbwy_4",
    170: "mds5_5",
    172: "mds5_3",
    781: "mds7st33",
})
TILE = 16


def bin_path(path):
    if path.suffix.lower() == ".bin":
        return path
    cue = path.read_text(encoding="utf-8-sig")
    match = re.search(
        r'FILE\s+"([^"]+)"\s+BINARY\s+TRACK\s+01\s+MODE2/2352\s+INDEX\s+01\s+00:00:00', cue, re.IGNORECASE
    )
    if not match:
        raise ValueError(f"{path}: expected a raw MODE2/2352 track starting at 00:00:00")
    return path.parent / match[1]


def expand(data):
    """FF7 LZS starts with the compressed size and a zeroed 4 KiB history."""
    if len(data) < 4 or struct.unpack_from("<I", data)[0] != len(data) - 4:
        raise ValueError("Invalid LZS length. Check the USA Disc 1 image and sector format.")
    out = bytearray()
    pos = 4
    while pos < len(data):
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if pos == len(data):
                break
            if flags & (1 << bit):
                out.append(data[pos])
                pos += 1
            else:
                lo, hi = data[pos : pos + 2]
                pos += 2
                slot = lo | ((hi & 0xF0) << 4)
                # The ring cursor starts 18 bytes before slot zero.
                distance = (len(out) - 18 - slot) % 4096 or 4096
                for _ in range((hi & 15) + 3):
                    out.append(out[-distance] if distance <= len(out) else 0)
    return out


def read_field(disc, name):
    # Use the same raw sector positions as g_FieldFileInfo.
    header = (ROOT / "include/retail_files.h").read_text()

    def read(kind):
        label = f"FIELD_{name}_{kind}"
        lba, size = (
            int(re.search(rf"^#define {prefix}_{label} (\d+)", header, re.MULTILINE)[1])
            for prefix in ("LBA", "SIZE")
        )
        disc.seek(lba * 2352)
        data = b"".join(disc.read(2352)[24:2072] for _ in range((size + 2047) // 2048))
        return expand(data[:size])

    return read("DAT"), read("MIM")


def load_vram(mim):
    """FieldLoadMimToVram uses word coordinates, with two 8-bit texels per word."""
    vram = bytearray(2048 * 512)
    offset = 0
    for block in range(3):
        if block == 2 and struct.unpack_from("<I", mim, offset)[0] == 0:
            break
        size, x, y, w, h = struct.unpack_from("<I4H", mim, offset)
        if not block:
            # LoadImage always uploads 16 rows, even for shorter palette blocks.
            x, y, w, h = 0, 480, 256, 16
        if x + w > 1024 or y + h > 512 or offset + 12 + w * h * 2 > len(mim):
            raise ValueError("Invalid MIM upload rectangle")
        for row in range(h):
            src = offset + 12 + row * w * 2
            dst = (y + row) * 2048 + x * 2
            vram[dst : dst + w * 2] = mim[src : src + w * 2]
        offset += size
    return vram


@dataclass(frozen=True)
class Tile:
    x: int
    y: int
    u: int
    v: int
    clut: int
    page: int
    depth: int = 4095
    parameter: int = 0
    state: int = 0


def packets(dat):
    """Mirror FieldBackgroundInitPackets: bg1[] contains layers 0 and 1 only."""
    scripts, _, tilemap, camera = struct.unpack_from("<4I", dat)
    base = scripts - 28  # seven PS1 addresses precede the scripts
    data = dat[tilemap - base : camera - base]
    layer0, pages, layer1, end = struct.unpack_from("<4I", data)
    page_start = pages
    record = 16
    tiles = []
    for layer, offset in enumerate((layer0, layer1)):
        while True:
            (y,) = struct.unpack_from("<h", data, record)
            record += 2
            if y == 0x7FFF:
                break
            first, count = struct.unpack_from("<HH", data, record)
            record += 4
            if layer == 0 and y == 0x7FFE:
                # addPrim prepends. This draw mode executes BEFORE the preceding
                # group of sprites, all read using the current page below.
                pages += 2
                continue
            if first != len(tiles):
                raise ValueError(f"Unexpected bg1 index {first}, expected {len(tiles)}")
            for _ in range(count):
                if layer == 0:
                    (page,) = struct.unpack_from("<H", data, pages)
                    tiles.append(Tile(*struct.unpack_from("<hhBBH", data, offset), page))
                    offset += 8
                else:
                    tiles.append(Tile(*struct.unpack_from("<hhBBHHHBB", data, offset)))
                    offset += 14
        if offset != (end if layer else page_start):
            raise ValueError(f"Unexpected layer {layer} size")
    return tiles


def decode_tiles(tiles, vram):
    """Retain the STP bit. 0x8000 is opaque black on a normal sprite."""
    words = np.frombuffer(vram, dtype="<u2").reshape(512, 1024)
    indices = words.view(np.uint8)
    result = np.empty((len(tiles), TILE, TILE), np.uint16)
    for i, t in enumerate(tiles):
        if (t.page >> 7) & 3 != 1 or t.u > 240 or t.v > 240:
            raise ValueError("Expected 8-bit, non-wrapping field tiles")
        cx = (t.clut & 63) * 16
        palette = words[t.clut >> 6, cx : cx + 256]
        x = (t.page & 15) * 128 + t.u
        y = (t.page & 16) * 16 + t.v
        result[i] = palette[indices[y : y + TILE, x : x + TILE]]
    return result


def rgb(words):
    values = np.stack([((words >> shift) & 31) for shift in (0, 5, 10)], axis=-1)
    return ((values << 3) | (values >> 2)).astype(np.uint8)


def extract(cue, field_id=FIELD):
    expected = FIELDS[field_id]
    with bin_path(cue).open("rb") as disc:
        dat, mim = read_field(disc, expected.upper())
    scripts, _, _, _, triggers = struct.unpack_from("<5I", dat)
    name = struct.unpack_from("<9s", dat, triggers - scripts + 28)[0].rstrip(b"\0")
    if name != expected.encode():
        raise ValueError(f"Unexpected field name {name!r} for {field_id}")
    tiles = packets(dat)
    # The elevator's actual packet extent is smaller than its camera limits.
    # Only the working canvas is translated. Atlas indices never change.
    x0 = min(t.x for t in tiles)
    y0 = min(t.y for t in tiles)
    tiles = [replace(t, x=t.x - x0, y=t.y - y0) for t in tiles]
    return tiles, decode_tiles(tiles, load_vram(mim))


def region(t, scale=1):
    return np.s_[t.y * scale : (t.y + TILE) * scale, t.x * scale : (t.x + TILE) * scale]


@dataclass(frozen=True)
class Layer:
    parameter: int = 0
    state: int = 0
    blend: int = 0
    stack: int = 0

    @property
    def translucent(self):
        return bool(self.parameter & 128)


STATIC = Layer()


def contexts(tiles, words):
    """Split every phase by blend mode and per-pixel overlap, in draw order."""
    shape = max(t.y for t in tiles) + TILE, max(t.x for t in tiles) + TILE
    layers = {STATIC: np.zeros(shape, np.uint16)}
    owners = []
    # Smaller OT depth and, on ties, earlier packet win (addPrim prepends).
    for i in sorted(range(len(tiles)), key=lambda i: (tiles[i].depth, i)):
        t = tiles[i]
        key = Layer(t.parameter, t.state, (t.page >> 5) & 3 if t.parameter & 128 else 0)
        remaining = words[i] != 0
        while remaining.any():
            if key not in layers:
                layers[key] = np.zeros(shape, np.uint16)
            dst = layers[key][region(t)]
            mask = remaining & (dst == 0)
            if mask.any():
                dst[mask] = words[i][mask]
                owners.append((i, key, mask))
                remaining &= ~mask
            key = replace(key, stack=key.stack + 1)
    for key, layer in layers.items():
        # Restore opaque cutouts against the scene. Light must stay on black
        # because the PS1 blend operation still happens at draw time.
        if key != STATIC and not key.translucent:
            layer[layer == 0] = layers[STATIC][layer == 0]
    return {k: rgb(v) for k, v in layers.items()}, owners

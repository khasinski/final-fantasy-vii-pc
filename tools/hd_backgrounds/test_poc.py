#!/usr/bin/env python3
"""Exercise the local catalog, real portable CLI and the Midgar atlases."""

import hashlib
import io
import json
import os
import shutil
import subprocess
import tempfile
import threading
import unittest
import urllib.request
import zipfile
from pathlib import Path

from serve_poc import ARCHIVE, LATEST, OUTPUT, server

PACKETS = dict(enumerate((1115, 1280, 1316, 1211, 1025, 453, 1543, 1667, 1550, 1708), start=116))
PACKETS.update({
    126: 1330,
    127: 827,
    128: 1169,
    129: 1540,
    130: 1660,
    131: 1560,
    132: 1708,
    133: 890,
    134: 1712,
    135: 1228,
    136: 295,
    137: 392,
    138: 580,
    139: 944,
    140: 861,
    141: 903,
    142: 619,
    143: 1004,
    144: 1174,
    145: 1137,
    146: 353,
    147: 669,
    148: 939,
    149: 1043,
    150: 732,
    151: 1661,
    152: 885,
    153: 925,
    154: 917,
    155: 854,
    156: 1310,
    157: 1273,
    158: 1146,
    159: 1405,
    160: 583,
    161: 384,
    162: 612,
    163: 345,
    164: 193,
    165: 300,
    167: 672,
    170: 474,
    172: 1308,
    781: 669,
})
KEY = "2c564fca310b9f49"
BINARY = OUTPUT.parent / "native" / "final-fantasy-vii-pc"


class PackTest(unittest.TestCase):
    def setUp(self):
        httpd = server(0)
        self.addCleanup(httpd.server_close)
        thread = threading.Thread(target=httpd.serve_forever, daemon=True)
        thread.start()
        self.addCleanup(thread.join)
        self.addCleanup(httpd.shutdown)
        self.base = f"http://127.0.0.1:{httpd.server_port}"

    def test_download(self):
        with urllib.request.urlopen(self.base + LATEST, timeout=5) as response:
            catalog = json.load(response)
        self.assertEqual(catalog["url"], self.base + "/" + ARCHIVE)
        with urllib.request.urlopen(catalog["url"], timeout=5) as response:
            data = response.read()
        self.assertEqual(len(data), catalog["bytes"])
        self.assertEqual(hashlib.sha256(data).hexdigest(), catalog["sha256"])
        with zipfile.ZipFile(io.BytesIO(data)) as pack:
            manifest = json.loads(pack.read("manifest.json"))
            self.assertEqual(manifest["version"], catalog["version"])
            entries = manifest["atlases"]
            self.assertEqual(manifest, json.loads((OUTPUT / "manifest.json").read_text()))
            self.assertCountEqual([e["field_id"] for e in entries], PACKETS.keys())
            members = {"manifest.json"}
            for entry in entries:
                field = entry["field_id"]
                key = 0xCBF29CE484222325
                for c in f"ff7-field-{field:04}".encode():
                    key = (key ^ c) * 0x100000001B3 % (1 << 64)
                key = f"{key:016x}"
                self.assertEqual(entry["key"], key)
                report = entry["registration"]
                self.assertEqual(report["packets"], PACKETS[field])
                self.assertGreaterEqual(report["inliers"], 12)
                self.assertGreaterEqual(report["matches_within_6px"], 12)
                self.assertLessEqual(report["median_accepted_4x_px"], 4)
                edit_path = Path(__file__).parent / "corrections" / f"{field:04}.json"
                if edit_path.exists():
                    edit = json.loads(edit_path.read_text())
                    self.assertEqual(report["correction"], edit)
                    for k in ("source_sha256", "generated_sha256"):
                        self.assertEqual(report[k], edit[k])
                if field == 117:
                    self.assertEqual(key, KEY)
                self.assertEqual(entry["file"], key + "." + catalog["format"])
                self.assertEqual(
                    entry["reference_file"], key + (".ref.png" if catalog["format"] == "webp" else ".png")
                )
                for file, digest in (("file", "atlas_sha256"), ("reference_file", "reference_sha256")):
                    members.add(entry[file])
                    self.assertEqual(hashlib.sha256(pack.read(entry[file])).hexdigest(), entry[digest])
            self.assertCountEqual(pack.namelist(), members)

    def test_cells(self):
        for entry in json.loads((OUTPUT / "manifest.json").read_text())["atlases"]:
            with self.subTest(field=entry["field_id"]):
                self.check_cells(entry)

    def check_cells(self, entry):
        try:
            import numpy as np
            from PIL import Image
        except ImportError:
            self.skipTest("Use uv run --with numpy --with pillow for the disc pixel test")
        from field import DEFAULT_CUE, FIELDS, STATIC, contexts, extract, region, rgb

        field_id = entry["field_id"]
        tiles, words = extract(Path(os.environ.get("FF7_DISC", DEFAULT_CUE)), field_id)
        count = PACKETS[field_id]
        rows = (count + 15) // 16
        self.assertEqual(len(tiles), count)
        if field_id == 117:
            self.assertEqual(
                hashlib.sha256(words.astype("<u2").tobytes()).hexdigest(),
                "18b7177e71f1aa3ab3e853ff3ab1c6fae821304764b573922bcf8489ffdd98ae",
            )
            self.assertEqual([tiles[i].page for i in (0, 751, 752, 1279)], [134, 138, 182, 140])
        with zipfile.ZipFile(OUTPUT / ARCHIVE) as pack:

            def read(name):
                return np.array(Image.open(io.BytesIO(pack.read(name))).convert("RGB"))

            material = read(entry["file"])
            if entry["file"].endswith(".webp"):
                reference = read(entry["reference_file"])
            else:
                material, reference = np.vsplit(material, 2)

        def unpack(plane):
            self.assertEqual(plane.shape, (rows * 68, 1088, 3))
            cells = plane.reshape(rows, 68, 16, 68, 3).transpose(0, 2, 1, 3, 4).reshape(rows * 16, 68, 68, 3)
            core = cells[:, 2:-2, 2:-2]
            expected = np.pad(core, ((0, 0), (2, 2), (2, 2), (0, 0)), mode="edge")
            self.assertTrue(np.array_equal(cells, expected))
            self.assertFalse(core[count:].any())
            return core[:count]

        hd, ref = unpack(material), unpack(reference)
        self.assertTrue(np.array_equal(ref, rgb(words).repeat(4, axis=1).repeat(4, axis=2)))
        self.assertFalse(np.array_equal(hd, ref))

        self.assertFalse(hd[~ref.any(axis=-1)].any())

        layers, owners = contexts(tiles, words)
        report = entry["registration"]
        self.assertEqual(report["source_sha256"], hashlib.sha256(layers[STATIC].tobytes()).hexdigest())
        self.assertEqual(report["layers"], len(layers))
        if "correction" in report:
            # Every visible foreground texel in the ZIP must sample the
            # reviewed correction while retaining its original packet index.
            with Image.open(OUTPUT / FIELDS[field_id] / "registered.png") as im:
                preview = np.array(im.convert("RGB"))
            checked = 0
            for i, key, mask in owners:
                if key != STATIC or tiles[i].depth != report["correction"]["depth"]:
                    continue
                visible = mask.repeat(4, axis=0).repeat(4, axis=1) & ref[i].any(axis=2)
                expected = preview[region(tiles[i], 4)][visible]
                self.assertTrue(np.array_equal(hd[i][visible], expected))
                checked += len(expected)
            self.assertGreater(checked, 0)
        assigned = np.zeros_like(words)
        for i, _, mask in owners:
            assigned[i] += mask
        self.assertTrue(np.array_equal(assigned, words != 0))
        # Test all animated effects directly in the decoded ZIP. Two phases
        # may have different coverage and may use different CLUTs.
        groups = {}
        for i, t in enumerate(tiles):
            if t.state:
                group = (t.parameter, (t.page >> 5) & 3, t.x, t.y)
                for other in groups.setdefault(group, []):
                    if t.state == tiles[other].state:
                        continue
                    same = np.all(ref[i] == ref[other], axis=2)
                    self.assertTrue(
                        np.array_equal(hd[i][same], hd[other][same]),
                        f"Changed stationary texels in cells {i} and {other}",
                    )
                groups[group].append(i)
        if field_id != 117:
            return

        # Widescreen slides at the boundaries. Check the entire 512x512 room,
        # including all four corners, with the original packet geometry.
        coverage = np.zeros((512, 512), bool)
        fans = {1: {}, 2: {}}
        for i, t in enumerate(tiles):
            if t.parameter == 0:
                coverage[region(t)] = True
            elif t.parameter == 2:
                fans[t.state][(t.x, t.y)] = i
        self.assertTrue(coverage.all())
        self.assertEqual(len(fans[1]), 24)
        self.assertEqual(fans[1].keys(), fans[2].keys())
        changed = 0
        for position, first in fans[1].items():
            second = fans[2][position]
            changed += np.count_nonzero(hd[first] != hd[second])
        self.assertGreater(changed, 0)

    @unittest.skipUnless(BINARY.is_file(), "Build the native downloader to exercise CLI installation")
    def test_portable_install(self):
        with tempfile.TemporaryDirectory(dir=OUTPUT) as tmp:
            game = shutil.copy2(BINARY, tmp)
            env = dict(os.environ, FF7_HD_SERVER=self.base, PSYZ_HEADLESS="1", NO_PROXY="127.0.0.1")
            env.pop("FF7_HD_BACKGROUNDS", None)
            env.pop("FF7_SETTINGS", None)

            def run(flag):
                return subprocess.run([game, "--portable", flag], cwd=tmp, env=env, timeout=30, check=False)

            self.assertEqual(run("--download-backgrounds").returncode, 0)
            root = Path(tmp) / "userdata/mods/hd-backgrounds"
            active = json.loads((root / "active.json").read_text())
            self.assertEqual(active["sha256"], json.loads((OUTPUT / "latest.json").read_text())["sha256"])
            self.assertEqual(run("--verify-backgrounds").returncode, 0)
            if os.environ.get("FF7_TEST_HD_GPU") == "1":
                for field in PACKETS:
                    with self.subTest(field=field):
                        self.check_renderer(game, Path(tmp), env, field)
            pack = root / active["directory"]
            entry = json.loads((pack / "manifest.json").read_text())["atlases"][-1]
            (pack / entry["reference_file"]).write_bytes(b"corrupt")
            self.assertNotEqual(run("--verify-backgrounds").returncode, 0)

    def check_renderer(self, game, work, env, field):
        """A successful GPU upload alone cannot prove that sprites select the atlas."""
        import numpy as np
        from field import DEFAULT_CUE
        from PIL import Image

        # Wait through the opening movie and train zoom. Read multiple video
        # fields because some builds capture a blank back buffer on alternate
        # fields even with HD off. Report this separately from atlas selection.
        frame = 8700 if field == 116 else 700
        sample = range(frame, frame + 8)
        settings = work / "settings.txt"
        env.update(
            FF7_SETTINGS=str(settings),
            FF7_DISC=str(Path(env.get("FF7_DISC", DEFAULT_CUE)).resolve()),
            PSYZ_HEADLESS="gpu",
            SDL_AUDIODRIVER="dummy",
            FF7_START=f"1:{field}",
            FF7_PAD="100:800,110:0,250:1000,255:0,300:20,305:0,380:20,385:0",
            FF7_CAPTURE_AT=",".join(map(str, sample)),
            FF7_FRAME_LIMIT=str(sample.stop),
            FF7_CAPTURE="field",
        )
        frames = []
        for enabled in ("Off", "On"):
            settings.write_text(
                f"resolution = 4x\nwidescreen = On\nskip-intro = On\nskip-movies = On\nspeed = 4x\nhd-backgrounds = {enabled}\nvsync = Off\n"
            )
            captures = {n: work / f"field.{n}.ppm" for n in sample}
            for path in captures.values():
                path.unlink(missing_ok=True)
            proc = subprocess.run(
                [game, "--portable"], cwd=work, env=env, timeout=150, check=True, capture_output=True
            )
            if enabled == "On":
                entries = json.loads((OUTPUT / "manifest.json").read_text())["atlases"]
                key = next(e["key"] for e in entries if e["field_id"] == field)
                self.assertIn(f"HD sprite atlas {key}".encode(), proc.stderr + proc.stdout)
            else:
                self.assertNotIn(b"HD sprite atlas ", proc.stderr + proc.stdout)
            visible = {}
            for n, path in captures.items():
                with Image.open(path) as im:
                    pixels = np.array(im)
                    # The other back buffer can contain a lone sprite on
                    # black (mds7st1). A nonempty bounding box is insufficient.
                    if np.mean(np.any(pixels != 0, axis=2)) > 0.05:
                        visible[n] = pixels
            print(f"Field {field} HD {enabled} visible {len(visible)}/{len(sample)}", flush=True)
            frames.append(visible)
        a, b = frames
        if field == 781 and not a and not b:
            # Direct start lacks the story state for this station variant.
            # Require both its own GPU upload (above) and byte identity with
            # the playable platform. Neither establishes a visible replay.
            by_id = {e["field_id"]: e for e in entries}
            for digest in ("atlas_sha256", "reference_sha256"):
                self.assertEqual(by_id[147][digest], by_id[781][digest])
            self.skipTest("mds7st33 direct start is black in both modes. Check during story playback.")
        self.assertTrue(a, "No visible frame with HD Off")
        self.assertTrue(b, "No visible frame with HD On")
        # Adjacent video fields can show the same logic frame. Prefer an
        # exact match and never compare an empty capture to a rendered scene.
        pairs = [(abs(i - j), i, j) for i in a for j in b]
        delta, i, j = min(pairs)
        self.assertLessEqual(delta, 1)
        if field in (140, 141, 142):
            # The train alarm flashes at slightly different times between
            # runs. Break timestamp ties by matching the lighting phase.
            levels_a = {n: frame.mean() for n, frame in a.items()}
            levels_b = {n: frame.mean() for n, frame in b.items()}
            _, i, j = min(
                (abs(levels_a[x] - levels_b[y]), x, y) for gap, x, y in pairs if gap == delta
            )
        normal, hd = a[i], b[j]
        self.assertEqual(normal.shape, hd.shape)
        self.assertLess(np.mean(np.abs(normal.astype(np.int16) - hd)), 25, "Unrelated scenes")
        height, width = hd.shape[:2]
        self.assertAlmostEqual(width / height, 16 / 9, places=2)
        if field in (127, 164) or 139 <= field <= 142:
            # Look for the bridge, corridor or train door's hidden matte.
            def matte_pixels(frame):
                r, g, b = frame[:, :, :3].transpose(2, 0, 1)
                if field in (127, 164):
                    # The 4× filter can darken a one-pixel fringe.
                    green = (g < 60) if field == 164 else (g > 110)
                    return np.count_nonzero((r < 60) & green & (b > 110))
                return np.count_nonzero((r < 32) & (g > 224) & (b > 224))

            old, new = matte_pixels(normal), matte_pixels(hd)
            print(f"Field {field} matte pixels off/on {old}/{new}", flush=True)
            if old == 0:
                self.assertEqual(new, 0, "HD frame exposed the color matte")
        # Narrow fields and the blank route monitor have large black areas.
        # Require a change across a quarter of the visible content and keep
        # the absolute floor so that a few animated sprites cannot pass.
        content = np.any((normal | hd) != 0, axis=2)
        changed = np.any(normal != hd, axis=2)
        fraction = float(changed.sum() / content.sum())
        print(f"Field {field} GPU HD difference {changed.mean():.1%} ({fraction:.1%} of content)", flush=True)
        self.assertGreater(changed.mean(), 0.05, "Too few screen pixels changed")
        self.assertGreater(fraction, 0.25, "HD material was not selected")
        if field == 117:
            self.assertTrue(hd[:, :8].any() and hd[:, -8:].any(), "Empty widescreen edge")


if __name__ == "__main__":
    unittest.main()

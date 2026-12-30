#!/usr/bin/env python3
# /// script
# requires-python = ">=3.11,<3.15"
# dependencies = ["numpy", "opencv-python-headless", "pillow", "torch", "spandrel"]
# ///
"""Build the opening mission pack using private imagegen edits of the native fields."""

import argparse
import hashlib
import importlib.util
import io
import json
import os
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

if (
    __name__ == "__main__"
    and sys.prefix == sys.base_prefix
    and shutil.which("uv")
    and any(importlib.util.find_spec(m) is None for m in ("cv2", "numpy", "PIL", "torch", "spandrel"))
):
    # The system Python on the authoring machine has no imaging packages.
    os.execvp("uv", ["uv", "run", "--python", "3.13", "--script", __file__, *sys.argv[1:]])

import cv2
import numpy as np
from field import (
    DEFAULT_CUE,
    FIELD,
    FIELDS,
    ROOT,
    STATIC,
    TILE,
    contexts,
    extract,
    region,
    rgb,
)
from PIL import Image

OUTPUT = ROOT / "build" / "hd-poc"
WEIGHTS = Path.home() / "Backups/parasite-eve-pc/2026-10-27-hd-animated/models/RealESRNet_x4plus.pth"
MODEL_HASH = "a820b9bde89a874d7599d545567308ce6c128fc8754a53208eda016d40aa81df"
SCALE, BORDER, COLS = 4, 2, 16
CELL = TILE * SCALE + 2 * BORDER
VERSION = "0.2.0"
ARCHIVE = "ff7-hd-poc.zip"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def field_key(field_id):
    h = 14695981039346656037
    for byte in f"ff7-field-{field_id:04d}".encode("ascii"):
        h = ((h ^ byte) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return f"{h:016x}"


def load_model(weights):
    """Match PE's full-context RealESRNet source restoration for each state."""
    import torch
    from spandrel import ModelLoader

    if sha(weights.read_bytes()) != MODEL_HASH:
        raise ValueError("Expected the PE RealESRNet_x4plus checkpoint")
    torch.set_num_threads(4)
    device = "mps" if torch.backends.mps.is_available() else "cpu"
    model = ModelLoader().load_from_file(str(weights)).to(device).eval()
    return model, device


def restore(layers, model, device):
    import torch

    result = {}
    with torch.inference_mode():
        for name, pixels in layers.items():
            print(f"Restoring {name} on {device}", flush=True)
            data = torch.from_numpy(pixels.astype(np.float32) / 255).permute(2, 0, 1)[None].to(device)
            output = model(data).squeeze(0).clamp(0, 1).permute(1, 2, 0).cpu().numpy()
            result[name] = np.rint(output * 255).astype(np.uint8)
    return result


def matches(target, moving):
    sift = cv2.SIFT_create(nfeatures=4000)
    clahe = cv2.createCLAHE(2, (8, 8))

    def features(image):
        return sift.detectAndCompute(clahe.apply(cv2.cvtColor(image, cv2.COLOR_RGB2GRAY)), None)

    a, da = features(target)
    b, db = features(moving)
    if da is None or db is None:
        raise ValueError("No registration features")
    pairs = cv2.BFMatcher().knnMatch(db, da, k=2)
    good = [m for m, n in pairs if m.distance < 0.72 * n.distance]
    if len(good) < 12:
        raise ValueError("Too few matches for reliable registration")
    return np.float32([b[m.queryIdx].pt for m in good]), np.float32([a[m.trainIdx].pt for m in good])


def blend(a, b, weight):
    return np.clip(np.rint(a + (b.astype(np.float32) - a) * weight[..., None]), 0, 255).astype(np.uint8)


def feather(mask):
    return np.clip(
        cv2.distanceTransform(np.pad(mask.astype(np.uint8), 1), cv2.DIST_L2, 5)[1:-1, 1:-1] / 8, 0, 1
    )


def register(native, generated, source):
    """PE register_anchors.py gates, followed by an independent test at 4x."""
    h, w = native.shape[:2]
    hd = (w * SCALE, h * SCALE)
    image = cv2.resize(generated, hd, interpolation=cv2.INTER_CUBIC)
    src, dst = matches(native, cv2.resize(image, (w, h), interpolation=cv2.INTER_AREA))
    matrix, mask = cv2.estimateAffine2D(src, dst, method=cv2.RANSAC, ransacReprojThreshold=1.5, maxIters=6000)
    if matrix is None or mask.sum() < 12:
        raise ValueError("Insufficient affine inliers")
    singular = np.linalg.svd(matrix[:, :2], compute_uv=False)
    corners = np.float32([[0, 0], [w, 0], [0, h], [w, h]])

    def residual(points, targets):
        return np.linalg.norm(points @ matrix[:, :2].T + matrix[:, 2] - targets, axis=1)

    shift = residual(corners, corners).max()
    err = residual(src, dst)[mask.ravel() != 0]
    if singular.min() <= 0.85 or singular.max() >= 1.18 or shift >= 0.14 * np.hypot(w, h):
        raise ValueError("Excessive framing change")
    high = matrix.copy()
    high[:, 2] *= SCALE
    warped = cv2.warpAffine(image, high, hd, flags=cv2.INTER_CUBIC)
    valid = cv2.warpAffine(np.ones(hd[::-1], np.uint8), high, hd, flags=cv2.INTER_NEAREST)
    fixed = blend(source, warped, feather(valid))

    # No second transform. Check the actual registered image at atlas scale.
    a, b = matches(repeat4(native), fixed)
    distance = np.linalg.norm(a - b, axis=1)
    accepted = distance[distance <= 1.5 * SCALE]
    if len(accepted) < 12 or np.median(accepted) > SCALE:
        raise ValueError("Registered 4x image fails the native landmark check")
    report = {
        "matrix_native": matrix.tolist(),
        "matches": len(src),
        "inliers": len(err),
        "median_native_px": float(np.median(err)),
        "max_corner_shift_native_px": float(shift),
        "checks_4x": len(distance),
        "matches_within_6px": len(accepted),
        "median_accepted_4x_px": float(np.median(accepted)),
        "uncovered_pixels": int((valid == 0).sum()),
    }

    # PE assemble_sources.py fixes broad illumination once for all phases.
    def low(im):
        return cv2.GaussianBlur(im.astype(np.float32), (0, 0), 16)

    gain = np.clip((low(source) + 8) / (low(fixed) + 8), 0.4, 2.5)
    return np.clip(np.rint(fixed * gain), 0, 255).astype(np.uint8), report


def repeat4(a):
    return a.repeat(SCALE, axis=0).repeat(SCALE, axis=1)


def paint(tiles, layers, owners, restored, registered):
    # Protect sparse foreground details and the exact native occlusion contour.
    depths = np.zeros(layers[STATIC].shape[:2], np.uint16)
    for i, key, mask in owners:
        if key == STATIC:
            depths[region(tiles[i])][mask] = tiles[i].depth
    kernel = np.ones((3, 3), np.uint8)
    contour = cv2.morphologyEx(depths, cv2.MORPH_GRADIENT, kernel) != 0
    switches = sorted((k for k in layers if k.parameter and not k.translucent), key=lambda k: k.state)
    motion = np.zeros(depths.shape, bool)
    for key in switches:
        motion |= np.any(layers[key] != layers[STATIC], axis=2)
    common = feather(repeat4(cv2.dilate(motion.astype(np.uint8), kernel)))
    edge = cv2.GaussianBlur(repeat4(contour.astype(np.float32)), (0, 0), 2)
    fixed = blend(registered, restored[STATIC], np.maximum(common, edge))
    result = dict(restored)
    result[STATIC] = fixed
    for key in switches:
        result[key] = blend(fixed, restored[key], common)
        unchanged = repeat4(np.all(layers[key] == layers[STATIC], axis=2))
        result[key][unchanged] = fixed[unchanged]
    # Lock matching texels between phases of a switch or an additive effect.
    # Comparing in native space keeps the mask identical on all four subpixels.
    seen = []
    for key in sorted(layers, key=lambda k: k.state):
        if not key.parameter or not key.state:
            continue
        for other in seen:
            if (other.parameter, other.blend, other.stack) == (key.parameter, key.blend, key.stack):
                same = np.all(layers[key] == layers[other], axis=2) & layers[key].any(axis=2)
                if same.any():
                    mask = repeat4(same)
                    result[key][mask] = result[other][mask]
        seen.append(key)
    return result


def pack_cells(tiles, words, owners, art):
    inner = TILE * SCALE
    material = np.zeros((len(tiles), inner, inner, 3), np.uint8)
    for i, name, mask in owners:
        active = repeat4(mask)
        material[i][active] = art[name][region(tiles[i], SCALE)][active]
    reference = rgb(words).repeat(SCALE, axis=1).repeat(SCALE, axis=2)
    material[~reference.any(axis=-1)] = 0

    def plane(cells):
        padded = np.pad(cells, ((0, 0), (BORDER, BORDER), (BORDER, BORDER), (0, 0)), mode="edge")
        if len(tiles) % COLS:
            padded = np.pad(padded, ((0, -len(tiles) % COLS), (0, 0), (0, 0), (0, 0)))
        rows = padded.reshape(-1, COLS, CELL, CELL, 3).transpose(0, 2, 1, 3, 4)
        return rows.reshape(-1, COLS * CELL, 3)

    return plane(material), plane(reference)


def png(pixels):
    stream = io.BytesIO()
    Image.fromarray(pixels).save(stream, format="PNG")
    return stream.getvalue()


def encode(field_id, material, reference, use_webp):
    key = field_key(field_id)
    files = {}
    if use_webp:
        name, ref = key + ".webp", key + ".ref.png"
        ppm = f"P6\n{material.shape[1]} {material.shape[0]}\n255\n".encode() + material.tobytes()
        files[name] = subprocess.check_output(
            ["cwebp", "-quiet", "-lossless", "-m", "3", "-o", "-", "--", "-"], input=ppm
        )
        files[ref] = png(reference)
    else:
        name = ref = key + ".png"
        files[name] = png(np.vstack([material, reference]))
    entry = {
        "field_id": field_id,
        "key": key,
        "file": name,
        "atlas_sha256": sha(files[name]),
        "reference_file": ref,
        "reference_sha256": sha(files[ref]),
    }
    # Check the final encoding, including every gutter, before publishing.
    with Image.open(io.BytesIO(files[name])) as image:
        decoded = np.asarray(image.convert("RGB"))
    if use_webp:
        with Image.open(io.BytesIO(files[ref])) as image:
            decoded_ref = np.asarray(image.convert("RGB"))
    else:
        decoded, decoded_ref = np.vsplit(decoded, 2)
    if not np.array_equal(decoded, material) or not np.array_equal(decoded_ref, reference):
        raise ValueError("Encoded atlas changed the source planes")
    return entry, files


def package(entries, files, port, use_webp):
    files["manifest.json"] = json.dumps({"version": VERSION, "atlases": entries}, indent=2).encode()
    archive = io.BytesIO()
    with zipfile.ZipFile(archive, "w") as z:
        for filename, data in files.items():
            z.writestr(zipfile.ZipInfo(filename), data)
    files[ARCHIVE] = archive.getvalue()
    latest = {
        "version": VERSION,
        "url": f"http://127.0.0.1:{port}/{ARCHIVE}",
        "sha256": sha(files[ARCHIVE]),
        "bytes": len(files[ARCHIVE]),
        "format": "webp" if use_webp else "png",
    }
    files["latest.json"] = json.dumps(latest, indent=2).encode()
    # Only publish finished products, with the catalog last.
    with tempfile.TemporaryDirectory(dir=OUTPUT) as tmp:
        for filename, data in files.items():
            (Path(tmp) / filename).write_bytes(data)
        for filename in files:
            (Path(tmp) / filename).replace(OUTPUT / filename)
    for entry in entries:
        for suffix in (".png",) if use_webp else (".webp", ".ref.png"):
            (OUTPUT / (entry["key"] + suffix)).unlink(missing_ok=True)
    print(OUTPUT / ARCHIVE, latest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cue", type=Path, default=DEFAULT_CUE, help="USA Disc 1 CUE or raw BIN")
    parser.add_argument("--extract-only", action="store_true", help="prepare the native imagegen edit target")
    parser.add_argument("--field", type=int, choices=FIELDS, help="build only this field")
    parser.add_argument("--art", type=Path, help="override the single-field edit (defaults to field 117)")
    parser.add_argument("--weights", type=Path, default=WEIGHTS)
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--png", action="store_true", help="force the combined PNG fallback")
    args = parser.parse_args()
    cv2.setNumThreads(1)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    selected = args.field or (FIELD if args.art else None)
    ids = [selected] if selected else FIELDS
    use_webp = not args.png and bool(shutil.which("cwebp"))
    entries, files = [], {}
    model = None
    for field_id in ids:
        name = FIELDS[field_id]
        folder = OUTPUT if field_id == FIELD else OUTPUT / name
        folder.mkdir(exist_ok=True)
        print(f"Field {field_id} {name}", flush=True)
        tiles, words = extract(args.cue, field_id)
        layers, owners = contexts(tiles, words)
        native = layers[STATIC]
        Image.fromarray(native).save(folder / "native.png")
        if args.extract_only:
            continue
        path = args.art or folder / "generated.png"
        if not path.is_file():
            parser.error(f"Missing imagegen edit {path}. See METHODOLOGY.md.")
        with Image.open(path) as im:
            generated = np.array(im.convert("RGB"))
        if model is None:
            model, device = load_model(args.weights)
        restored = restore(layers, model, device)
        registered, report = register(native, generated, restored[STATIC])
        report.update(
            generated_sha256=sha(path.read_bytes()),
            source_sha256=sha(native.tobytes()),
            weights_sha256=MODEL_HASH,
            generated_size=list(generated.shape[:2]),
            packets=len(tiles),
            layers=len(layers),
        )
        art = paint(tiles, layers, owners, restored, registered)
        material, reference = pack_cells(tiles, words, owners, art)
        Image.fromarray(art[STATIC]).save(folder / "registered.png")
        (folder / "registration.json").write_text(json.dumps(report, indent=2))
        entry, planes = encode(field_id, material, reference, use_webp)
        entries.append(entry)
        files.update(planes)
    if entries:
        package(entries, files, args.port, use_webp)


if __name__ == "__main__":
    main()

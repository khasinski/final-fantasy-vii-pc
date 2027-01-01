#!/usr/bin/env python3
# /// script
# requires-python = ">=3.11,<3.15"
# dependencies = ["numpy", "opencv-python-headless", "pillow", "torch", "spandrel"]
# ///
"""Build the Disc 1 pack using private imagegen edits of the native fields."""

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
    Layer,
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
VERSION = "1.0.57"
ARCHIVE = "ff7-hd-poc.zip"
# Switch 1 covers these solid colors with the intact bridge or corridor.
SWITCH_MATTES = {127: [0, 255, 255], 164: [0, 0, 255]}
# Field-specific independently switched cutouts. A color can also occur
# elsewhere in a room (neon signs, flowers, rugs), so require ownership by
# the specified parameter and state in addition to the color match.
# Exclude visible signage (174, 582), switch 2 on the submarine console
# (407) and the painted red sliding doors (216, 219).
SWITCH_CUTOUTS = {
    # Closed train doors cover the cyan strip in each carriage.
    **{field: [(6, 16, [0, 255, 255])] for field in range(139, 143)},
    190: [(1, 1, [0, 255, 0])],
    203: [(1, 2, [0, 255, 0])],
    206: [(3, 2, [0, 255, 255]), (4, 2, [0, 255, 255])],
    210: [(1, 2, [0, 255, 0])],
    250: [(1, 1, [0, 255, 0])],
    273: [(1, 2, [0, 255, 0]), (2, 2, [0, 255, 0])],
    274: [(2, 2, [0, 255, 0])],
    275: [(2, 2, [0, 255, 0])],
    282: [(2, 1, [0, 255, 0])],
    283: [(2, 1, [0, 255, 0])],
    285: [(2, 1, [0, 255, 0])],
    322: [(1, 1, [0, 255, 0])],
    354: [(1, 1, [0, 255, 0])],
    362: [(1, 1, [0, 0, 255])],
    401: [(2, 1, [0, 255, 255])],
    407: [(1, 1, [0, 255, 255])],
    408: [(1, 1, [0, 255, 255])],
    424: [(31, 1, [255, 255, 0])],
    436: [(1, 1, [0, 255, 0])],
    444: [(1, 1, [0, 0, 255])],
    471: [(2, 1, [255, 0, 255])],
    544: [(2, 1, [0, 255, 0])],
    546: [(p, 1, [0, 255, 0]) for p in (1, 2, 3, 4)],
    586: [(4, 1, [0, 255, 0])],
    587: [(3, 1, [0, 255, 255])],
    591: [(2, 1, [0, 0, 255])],
    617: [(1, 1, [0, 255, 255])],
    631: [(1, 2, [0, 255, 255])],
    663: [(1, 1, [0, 255, 0])],
    672: [(1, 1, [255, 255, 0]), (2, 1, [255, 255, 0])],
    715: [(1, 1, [255, 0, 0]), (3, 1, [255, 0, 0])],
    731: [(1, 1, [0, 255, 255])],
    772: [(1, 1, [0, 255, 255])],
    779: [(1, 1, [0, 255, 255])],
}
# Dummy colors buried under opaque foreground packets in these two rooms.
CUTOUT_MATTES = {117: 0x03E0, 118: 0x001F}
KEY_COLORS = (0x001F, 0x03E0, 0x7C00, 0x03FF, 0x7C1F, 0x7FE0)
# Some CLUTs map the fill index to an off-primary or neutral color.
# Scope these to their original fields and to covered static packets.
# For example MKT_MENS has 17,119 covered samples of RGB (0, 214, 255).
FIELD_FILL_COLORS = {
    172: (0x6BE8,), 197: (0x7F40,), 199: (0x36AA,), 200: (0x13E0,),
    202: (0x34E6,), 204: (0x7F40,), 208: (0x03E1,), 209: (0x07C7,),
    211: (0x07FF,), 353: (0x035F,), 373: (0x03E6,), 389: (0x03E6,),
    411: (0x081F,), 431: (0x0FE0,), 432: (0x03E6,), 504: (0x03E6,),
    652: (0x7FFF, 0x7BDE), 725: (0x7C01, 0x7C20, 0x7C21), 726: (0x7FFF, 0x7BFF),
}


def hidden_mattes(field_id, words, owners):
    """Find fill colors only behind an opaque stationary owner."""
    if field_id in CUTOUT_MATTES:
        return CUTOUT_MATTES[field_id]
    colors = set()
    for i, key, mask in owners:
        if key.stack and not key.parameter:
            colors.update(words[i][mask].tolist())
    return sorted(colors.intersection(KEY_COLORS + FIELD_FILL_COLORS.get(field_id, ())))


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


def matches(target, moving, feature_limit=4000, *, radius=None, contrast=0.04, grid=(8, 8)):
    sift = cv2.SIFT_create(nfeatures=feature_limit, contrastThreshold=contrast)
    clahe = cv2.createCLAHE(2, grid)

    def features(image):
        return sift.detectAndCompute(clahe.apply(cv2.cvtColor(image, cv2.COLOR_RGB2GRAY)), None)

    a, da = features(target)
    b, db = features(moving)
    if da is None or db is None:
        raise ValueError("No registration features")
    candidates = None
    if radius is not None:
        # Identical trestle joints recur every 53×59 native pixels. Keep
        # both nearest-neighbour candidates within the same grid square.
        x = np.float32([p.pt for p in b])
        y = np.float32([p.pt for p in a])
        candidates = np.uint8(np.abs(x[:, None, 0] - y[None, :, 0]) < radius)
        candidates &= np.abs(x[:, None, 1] - y[None, :, 1]) < radius
    pairs = cv2.BFMatcher().knnMatch(db, da, k=2, mask=candidates)
    good = [m for m, n in (p for p in pairs if len(p) == 2) if m.distance < 0.72 * n.distance]
    if len(good) < 12:
        raise ValueError("Too few matches for reliable registration")
    return np.float32([b[m.queryIdx].pt for m in good]), np.float32([a[m.trainIdx].pt for m in good])


def blend(a, b, weight):
    return np.clip(np.rint(a + (b.astype(np.float32) - a) * weight[..., None]), 0, 255).astype(np.uint8)


def feather(mask):
    return np.clip(
        cv2.distanceTransform(np.pad(mask.astype(np.uint8), 1), cv2.DIST_L2, 5)[1:-1, 1:-1] / 8, 0, 1
    )


def mist_matches(target, fixed):
    # LIFE is almost entirely a low-contrast gradient. Seek independent
    # features with square local contrast windows at two scales as well as
    # the standard grid. Ignore the feathered border and repeated detections.
    h, w = target.shape[:2]
    distinct = []
    for grid in ((8, 8), (4, 12), (8, 24)):
        try:
            a, b = matches(target, fixed, 8000, contrast=0.01, grid=grid)
        except ValueError:
            continue
        for u, v in zip(a, b):
            if not (48 < u[0] < w - 48 and 48 < u[1] < h - 48):
                continue
            if all(np.linalg.norm(u - p) > 8 and np.linalg.norm(v - q) > 8 for p, q in distinct):
                distinct.append((u, v))
    if len(distinct) < 12:
        raise ValueError("Too few independent light features")
    return np.float32(distinct).transpose(1, 0, 2)


def sparse_landmarks(native, moving, *, color=False):
    """Find independent native landmarks at multiple local contrast scales."""
    pairs = []
    h, w = native.shape[:2]
    grids = [(8, 8), (4, 4), (12, 12), (16, 16)]
    if max(h, w) > 1.5 * min(h, w):
        grids.extend((max(2, round(w / size)), max(2, round(h / size))) for size in (40, 80))

    def collect(left, right, windows, scale=1):
        for grid in windows:
            try:
                src, dst = matches(left, right, 8000, contrast=0.01, grid=grid)
            except ValueError:
                continue
            if scale != 1:
                # Convert pixel centers back to the native coordinate system
                # before deduplication and the single global RANSAC fit.
                src = (src + 0.5) / scale - 0.5
                dst = (dst + 0.5) / scale - 0.5
            for a, b in zip(src, dst):
                if all(np.dot(a - x, a - x) > 4 and np.dot(b - y, b - y) > 4 for x, y in pairs):
                    pairs.append((a, b))

    collect(native, moving, grids)
    if color:
        # Tiny scenes such as hideway1 have few luminance edges. Look for
        # fine colored rails in each RGB channel, keeping the same gates.
        for scale in (1, 2):
            for channel in (0, 1, 2, None):
                if channel is None and scale == 1:
                    continue

                def project(image):
                    if channel is not None:
                        image = cv2.cvtColor(image[:, :, channel], cv2.COLOR_GRAY2RGB)
                    if scale == 1:
                        return image
                    return cv2.resize(image, None, fx=scale, fy=scale, interpolation=cv2.INTER_CUBIC)

                collect(project(native), project(moving), grids[:3], scale)
    if len(pairs) < 12:
        raise ValueError("Too few unique native features")
    return np.float32(pairs).transpose(1, 0, 2).copy()


def refine_geometry(native, warped, valid, sigma, factor=1):
    """Estimate a smooth local correction at native scale, before splitting poses."""
    h, w = native.shape[:2]
    if factor not in (1, 2):
        raise ValueError("Invalid registration scale")
    if factor == 2:
        native = cv2.resize(native, (w * 2, h * 2), interpolation=cv2.INTER_CUBIC)
        h, w = native.shape[:2]
    clahe = cv2.createCLAHE(2, (8, 8))

    def gray(im):
        return clahe.apply(cv2.cvtColor(im, cv2.COLOR_RGB2GRAY))

    target = gray(native)
    sample = gray(cv2.resize(warped, (w, h), interpolation=cv2.INTER_AREA))
    dis = cv2.DISOpticalFlow_create(cv2.DISOPTICAL_FLOW_PRESET_MEDIUM)
    dis.setFinestScale(0)
    flow = dis.calc(target, sample, None)
    back = dis.calc(sample, target, None)
    xy = np.indices((h, w), np.float32)[::-1].transpose(1, 2, 0)
    reverse = cv2.remap(back, xy + flow, None, cv2.INTER_LINEAR, borderMode=cv2.BORDER_REPLICATE)
    error = np.linalg.norm(flow + reverse, axis=2)
    # Suppress occlusions, missing edges and implausibly long jumps.
    weight = np.exp(-0.5 * (error / factor)**2) / (1 + (np.linalg.norm(flow, axis=2) / (6 * factor))**6)
    weight *= cv2.resize(valid, (w, h), interpolation=cv2.INTER_NEAREST)

    def blur(a):
        return cv2.GaussianBlur(a, (0, 0), sigma)

    field = blur(flow * weight[..., None]) / (blur(weight)[..., None] + 0.01)
    # Bound displacement and prevent folding at high-contrast boundaries.
    field /= np.maximum(1, np.linalg.norm(field, axis=2, keepdims=True) / (6 * factor))
    for _ in range(12):
        dy, dx = np.gradient(field, axis=(0, 1))
        if np.max(np.sum(dx**2 + dy**2, axis=2)) < 0.36:
            break
        field = cv2.GaussianBlur(field, (0, 0), 1.5)
    else:
        raise ValueError("Unstable local geometry")
    grid = np.indices(valid.shape, np.float32)[::-1].transpose(1, 2, 0)
    grid += cv2.resize(field, valid.shape[::-1], interpolation=cv2.INTER_CUBIC) * (SCALE / factor)
    return (cv2.remap(warped, grid, None, cv2.INTER_CUBIC),
            cv2.remap(valid, grid, None, cv2.INTER_NEAREST))


def register(native, generated, source, *, radius=None, mist=False, alignment=None):
    """PE register_anchors.py gates, followed by an independent test at 4x."""
    h, w = native.shape[:2]
    hd = (w * SCALE, h * SCALE)
    image = cv2.resize(generated, hd, interpolation=cv2.INTER_CUBIC)
    contrast = 0.01 if mist else (alignment or {}).get("contrast", 0.04)
    moving = cv2.resize(image, (w, h), interpolation=cv2.INTER_AREA)
    if alignment and alignment.get("sparse"):
        src, dst = sparse_landmarks(native, moving, color=alignment.get("color", False))
    else:
        src, dst = matches(native, moving, radius=radius, contrast=contrast)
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
    if alignment:
        warped, valid = refine_geometry(native, warped, valid, alignment["sigma"], alignment.get("factor", 1))
    fixed = blend(source, warped, feather(valid))
    if alignment and "structure_sigma" in alignment:
        # Preserve the restored scene's broad shapes and the edit's fine
        # textures. Limit contrast corrections near specular highlights.
        width = alignment["structure_sigma"]
        def structure(im):
            return cv2.GaussianBlur(im.astype(np.float32), (0, 0), width)
        anchor = source
        if "native_weight" in alignment:
            # Pull broad forms toward the disc when the restored image
            # reshaped an edge. Keep the edit's high frequencies intact.
            weight = alignment["native_weight"]
            if not (0 < weight <= 0.75 and 1.25 <= width <= 5):
                raise ValueError("Invalid native structure weights")
            anchor = cv2.addWeighted(cv2.resize(native, hd, interpolation=cv2.INTER_CUBIC),
                                     weight, source, 1 - weight, 0)
        delta = np.clip(structure(anchor) - structure(fixed), -48, 48)
        fixed = np.clip(np.rint(fixed + delta), 0, 255).astype(np.uint8)

    if alignment and alignment.get("mist_light"):
        if not mist:
            raise ValueError("Light calibration only supports the mist fields")
        # In a soft volume the useful landmarks are rays and haze. Recover
        # broad luminance from the disc without transferring color banding.
        original = cv2.resize(native.astype(np.float32), hd, interpolation=cv2.INTER_CUBIC)
        residual = cv2.cvtColor(original - fixed.astype(np.float32), cv2.COLOR_RGB2GRAY)
        light = cv2.GaussianBlur(residual, (0, 0), alignment["mist_light"])
        fixed = np.clip(np.rint(fixed + np.clip(light, -12, 12)[..., None]), 0, 255).astype(np.uint8)

    # Independent check at atlas scale. Never fit a transform to these matches.
    # Busy scenes can exhaust the native feature budget on the 16× larger
    # canvas. Search more landmarks without relaxing either residual bound.
    for limit in ((4000,) if radius or mist else (4000, 16000)):
        try:
            if mist:
                a, b = mist_matches(repeat4(native), fixed)
            else:
                a, b = matches(repeat4(native), fixed, limit, radius=radius * SCALE if radius else None)
        except ValueError:
            continue
        distance = np.linalg.norm(a - b, axis=1)
        accepted = distance[distance <= 1.5 * SCALE]
        if mist and not np.histogram(b[distance <= 1.5 * SCALE, 1], bins=3, range=(0, hd[1]))[0].all():
            continue
        if radius:
            bins, _, _ = np.histogram2d(*b[distance <= 1.5 * SCALE].T, bins=(2, 4),
                                        range=((0, hd[0]), (0, hd[1])))
            if bins.min() < 3:
                continue
        if len(accepted) >= 12 and np.median(accepted) <= SCALE:
            break
    else:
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


def correct_strip(fixed, registered, depths, edit):
    """Align the registered material to a thin foreground strip, never its coverage."""
    x, y = edit["origin_4x"]
    tx, ty, sx, sy = np.float32(edit["anchors_4x"]).T
    if edit["kind"] != "depth_strip_v1" or not np.all(np.diff(tx) > 0) or not np.all(np.diff(sx) > 0):
        raise ValueError("Invalid strip correction")
    # Each control point maps a destination post cap to its location in the
    # registered image. Move the entire column together to keep posts straight.
    h, w = fixed.shape[:2]
    cols = np.arange(w) - x
    dx = np.interp(cols, tx, sx - tx).astype(np.float32)
    dy = np.interp(cols, tx, sy - ty).astype(np.float32)
    yy, xx = np.indices((h, w), dtype=np.float32)
    aligned = cv2.remap(registered, xx + dx, yy + dy, cv2.INTER_CUBIC, borderMode=cv2.BORDER_REPLICATE)
    mask = repeat4((depths == edit["depth"]).astype(np.uint8))
    mask[:y] = 0
    mask[:, (cols < tx[0]) | (cols > tx[-1])] = 0
    # Include the gaps between bars to remove the old silhouette. Feather
    # the outer boundary into the deck and leave the rest of the map alone.
    weight = feather(cv2.dilate(mask, np.ones((33, 33), np.uint8)))
    return blend(fixed, aligned, weight)


def project_sign(dst, src, region, coverage):
    """Sample a plaque and its oblique edges in the same subpixel grid."""
    quad = np.float32(region["to"])
    u, v, w, h = cv2.boundingRect(quad)
    if u < 0 or v < 0 or u + w > dst.shape[1] or v + h > dst.shape[0] or not cv2.isContourConvex(quad):
        raise ValueError(f"Invalid sign placement for {region['word']}")
    local = (quad - np.float32([u, v]) + .5) * 4 - .5
    mat = cv2.getPerspectiveTransform(np.float32(region["from"]), local)
    size = (4 * w, 4 * h)
    large = cv2.warpPerspective(src, mat, size, flags=cv2.INTER_CUBIC)
    mask = cv2.fillConvexPoly(np.zeros(size[::-1], np.float32), np.rint(local).astype(np.int32), 1)
    target = dst[v:v + h, u:u + w]
    alpha = cv2.resize(mask, (w, h), interpolation=cv2.INTER_AREA)
    coverage[v:v + h, u:u + w] |= alpha > 0
    ink = cv2.resize(large * mask[..., None], (w, h), interpolation=cv2.INTER_AREA)
    light = cv2.GaussianBlur(target, (0, 0), 12)
    target[:] = np.rint(.78 * ink + .22 * light * alpha[..., None] + target * (1 - alpha[..., None]))


def apply_patches(canvas, folder, edit, *, coverage=None):
    """Register local imagegen edits against the aligned 4× canvas."""
    for patch in edit.get("patches", []):
        path = folder / patch["file"]
        if sha(path.read_bytes()) != patch["sha256"]:
            raise ValueError(f"Unexpected patch image {path}")
        x, y, w, h = patch["crop_4x"]
        dst = canvas[y : y + h, x : x + w]
        with Image.open(path) as im:
            src = np.array(im.convert("RGB"))
        for region in patch["regions"]:
            if edit["kind"] == "signs_v1":
                project_sign(dst, src, region, coverage[y:y + h, x:x + w])
                continue
            mat = cv2.getPerspectiveTransform(np.float32(region["from"]), np.float32(region["to"]))
            # The close-up is much larger than its final atlas region.
            supersample = np.diag([4., 4., 1.]) @ mat
            large = cv2.warpPerspective(src, supersample, (4 * w, 4 * h), flags=cv2.INTER_CUBIC)
            warped = cv2.resize(large, (w, h), interpolation=cv2.INTER_AREA)
            mask = cv2.fillPoly(np.zeros((h, w), np.uint8), [np.int32(region["mask"])], 1)
            dst[:] = blend(dst, warped, feather(mask))


def protect_motion(current, previous, motion):
    """Keep the original phase boundary and feather out into stationary art."""
    expanded = cv2.dilate(motion.astype(np.uint8), np.ones((5, 5), np.uint8))
    weight = feather(repeat4(expanded))
    # Include the outer canvas boundary where distanceTransform sees padding.
    weight[repeat4(motion)] = 1
    return blend(current, previous, weight)


def paint(tiles, layers, owners, restored, registered, edit=None, folder=None, matte=None, cutouts=(),
          *, motion_reference=None):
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
    if motion_reference is not None:
        if (edit and edit["kind"] != "signs_v1") or matte is not None or cutouts or not motion.any():
            raise ValueError("Phase protection requires an ordinary switched field")
        previous = blend(motion_reference, restored[STATIC], np.maximum(common, edge))
        fixed = protect_motion(fixed, previous, motion)
    for parameter, state, color in ([(1, 1, matte)] if matte is not None else cutouts):
        # Tiny switched features like the bridge handrail are narrower than
        # the feather. Give their phases full weight and use the intact
        # scene for the surrounding pixels contaminated by the matte.
        intact = Layer(parameter=parameter, state=state)
        holes = np.all(layers[STATIC] == color, axis=2)
        covered = np.any(layers[intact] != color, axis=2)
        if not (holes & covered).any() or (matte is not None and (holes & ~covered).any()):
            raise ValueError(f"Unexpected color matte coverage for {intact}")
        holes &= covered
        # Feather only toward real neighbors. The bridge touches the canvas
        # edge, where zero padding would reintroduce a cyan border.
        expanded = repeat4(cv2.dilate(holes.astype(np.uint8), kernel, iterations=4))
        band = np.minimum(cv2.distanceTransform(expanded, cv2.DIST_L2, 5) / 8, 1)
        fixed = blend(fixed, restored[intact], band)
        common = np.maximum(common, band)
    signs = edit and edit["kind"] == "signs_v1"
    if signs and edit.get("native_strokes_4x"):
        mask = np.zeros(fixed.shape[:2], np.uint8)
        for polygon in edit["native_strokes_4x"]:
            cv2.fillPoly(mask, [np.int32(polygon)], 1)
        corrected = blend(fixed, restored[STATIC], feather(mask))
        fixed = blend(corrected, fixed, np.maximum(common, repeat4(motion)))
    elif edit and not signs:
        corrected = correct_strip(fixed, registered, depths, edit)
        apply_patches(corrected, folder, edit)
        fixed = blend(corrected, fixed, common)
    result = dict(restored)
    result[STATIC] = fixed
    for key in switches:
        result[key] = blend(fixed, restored[key], common)
        unchanged = repeat4(np.all(layers[key] == layers[STATIC], axis=2))
        result[key][unchanged] = fixed[unchanged]
    if signs and edit.get("patches"):
        printed = np.zeros(fixed.shape[:2], bool)
        apply_patches(fixed, folder, edit, coverage=printed)
        for key in switches:
            # Door lights dither the floor by a few RGB555 steps.
            # Keep the print stable through those changes and leave
            # larger differences (the portal itself) untouched.
            delta = cv2.absdiff(layers[key], layers[STATIC]).max(axis=2)
            stationary = printed & repeat4(delta <= 33)
            result[key][stationary] = fixed[stationary]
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


def restore_switch_labels(layers, restored):
    """Keep the one-pixel strokes on the two-state illuminated sign in yufy2."""
    for key in (STATIC, Layer(parameter=6, state=1)):
        native = layers[key][48:80, 212:240]
        screen = restored[key][48 * SCALE:80 * SCALE, 212 * SCALE:240 * SCALE]
        # Restrict the correction to the colored screen inside the frame.
        # Both red and blue backgrounds have a strong chroma signal.
        mask = np.ptp(native, axis=2) > 115
        weight = feather(repeat4(mask))
        strokes = cv2.resize(native, screen.shape[1::-1], interpolation=cv2.INTER_CUBIC)
        screen[:] = blend(screen, strokes, weight)


def pad_cutouts(material, tiles, words, static):
    """Continue the underlying scene one HD sample into transparent cutouts."""
    # At 8× the GPU bilinear footprint straddles the native coverage edge.
    # Outer cell gutters cannot protect holes *inside* the 64×64 material.
    # Both fan states must sample the same stationary housing at that edge.
    kernel = np.ones((3, 3), np.uint8)
    for i, t in enumerate(tiles):
        if t.parameter & 128 or words[i].all():
            continue  # Additive light planes must remain on black.
        covered = repeat4(words[i] != 0)
        edge = (cv2.dilate(covered.astype(np.uint8), kernel) != 0) & ~covered
        material[i][edge] = static[region(t, SCALE)][edge]


def split_lights(tiles, words):
    """Match two complementary fragments of the same steady additive layer."""
    groups = {}
    for i, t in enumerate(tiles):
        if t.parameter == 128 and t.state == 0 and (t.page >> 5) & 3 == 1:
            groups.setdefault((t.x, t.y, t.depth), []).append(i)
    for indices in groups.values():
        if len(indices) != 2:
            continue
        a, b = indices
        # Both packets have STP colors. Their masks must partition the
        # entire tile, with no gaps, overlap, or animation.
        if (words[a].any() and words[b].any() and np.all((words[a] != 0) ^ (words[b] != 0))
                and np.all((words[a] | words[b]) & 0x8000)):
            yield a, b


def pad_split_lights(material, tiles, words):
    """Continue only the shared internal edge into the bilinear footprint."""
    kernel = np.ones((3, 3), np.uint8)
    for a, b in split_lights(tiles, words):
        for i, j in ((a, b), (b, a)):
            active = repeat4(words[i] != 0)
            rim = (cv2.dilate(active.astype(np.uint8), kernel) != 0) & ~active
            material[i][rim] = material[j][rim]


def atlas_columns(count):
    """Keep the original row stride unless it would exceed the 8192px plane."""
    rows = 8192 // CELL
    columns = max(COLS, (count + rows - 1) // rows)
    if count <= 0 or columns > 21:
        raise ValueError(f"{count} packets exceed the supported atlas size")
    return columns


def pack_cells(tiles, words, owners, art, *, cutout_matte=None):
    inner = TILE * SCALE
    material = np.zeros((len(tiles), inner, inner, 3), np.uint8)
    for i, name, mask in owners:
        active = repeat4(mask)
        material[i][active] = art[name][region(tiles[i], SCALE)][active]
    return finish_cells(tiles, words, owners, material, art[STATIC], cutout_matte)


def finish_cells(tiles, words, owners, material, static, cutout_matte):
    """Apply the same hidden colors and gutters to new or previously baked cells."""
    columns = atlas_columns(len(tiles))
    for i, name, mask in owners:
        if cutout_matte is not None and name.stack and not name.parameter:
            # Some base packets use a solid key color instead of a hole.
            # Only replace it when a nearer static packet owns that pixel.
            hidden = repeat4(mask & np.isin(words[i], cutout_matte))
            material[i][hidden] = static[region(tiles[i], SCALE)][hidden]
    reference = rgb(words).repeat(SCALE, axis=1).repeat(SCALE, axis=2)
    material[~reference.any(axis=-1)] = 0
    if cutout_matte is not None:
        pad_cutouts(material, tiles, words, static)
        pad_split_lights(material, tiles, words)

    def plane(cells):
        padded = np.pad(cells, ((0, 0), (BORDER, BORDER), (BORDER, BORDER), (0, 0)), mode="edge")
        if len(tiles) % columns:
            padded = np.pad(padded, ((0, -len(tiles) % columns), (0, 0), (0, 0), (0, 0)))
        rows = padded.reshape(-1, columns, CELL, CELL, 3).transpose(0, 2, 1, 3, 4)
        return rows.reshape(-1, columns * CELL, 3)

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
    # Keep a multi-gigabyte ZIP off the Python heap. Use a seekable file
    # so the deterministic header layout is unchanged. Publish catalog last.
    with tempfile.TemporaryDirectory(dir=OUTPUT) as tmp:
        stage = Path(tmp)
        archive = stage / ARCHIVE
        # CPython emits ZIP64 offsets from 2 GiB. Keep the original ZIP
        # layout for miniz while all offsets still fit unsigned 32 bits.
        original_limit = zipfile.ZIP64_LIMIT
        try:
            zipfile.ZIP64_LIMIT = 0xFFFFFFFE
            with zipfile.ZipFile(archive, "w", allowZip64=False) as z:
                for filename, data in files.items():
                    z.writestr(zipfile.ZipInfo(filename), data)
                    (stage / filename).write_bytes(data)
        finally:
            zipfile.ZIP64_LIMIT = original_limit
        with archive.open("rb") as stream:
            digest = hashlib.file_digest(stream, "sha256").hexdigest()
        latest = {
            "version": VERSION,
            "url": f"http://127.0.0.1:{port}/{ARCHIVE}",
            "sha256": digest,
            "bytes": archive.stat().st_size,
            "format": "webp" if use_webp else "png",
        }
        (stage / "latest.json").write_text(json.dumps(latest, indent=2))
        for filename in (*files, ARCHIVE, "latest.json"):
            (stage / filename).replace(OUTPUT / filename)
    for entry in entries:
        for suffix in (".png",) if use_webp else (".webp", ".ref.png"):
            (OUTPUT / (entry["key"] + suffix)).unlink(missing_ok=True)
    print(OUTPUT / ARCHIVE, latest)


def reuse_entry(entry, report, edit, use_webp):
    """Reuse only existing, verified planes for the same private inputs."""
    if not entry or entry["file"].endswith(".webp") != use_webp:
        return None
    meta = entry.get("registration")
    if (not meta or meta.get("correction") != edit or meta.get("alignment") != report.get("alignment")
            or meta.get("switch_cutouts") != report.get("switch_cutouts")
            or meta.get("split_light_pairs") != report.get("split_light_pairs")
            or any(meta.get(k) != v for k, v in report.items())):
        return None
    key = field_key(entry["field_id"])
    files = {}
    for kind, suffix, digest in (
        ("file", ".webp" if use_webp else ".png", "atlas_sha256"),
        ("reference_file", ".ref.png" if use_webp else ".png", "reference_sha256"),
    ):
        name = key + suffix
        path = OUTPUT / name
        if entry[kind] != name or not path.is_file():
            return None
        files[name] = path.read_bytes()
        if sha(files[name]) != entry[digest]:
            return None
    return entry, files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cue", type=Path, default=DEFAULT_CUE, help="USA Disc 1 CUE or raw BIN")
    parser.add_argument("--extract-only", action="store_true", help="prepare the native imagegen edit target")
    parser.add_argument("--field", type=int, choices=FIELDS, help="build only this field")
    parser.add_argument("--art", type=Path, help="override the single-field edit (defaults to field 117)")
    parser.add_argument("--weights", type=Path, default=WEIGHTS)
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--png", action="store_true", help="force the combined PNG fallback")
    parser.add_argument("--reuse", action="store_true", help="reuse verified unchanged local atlases")
    args = parser.parse_args()
    cv2.setNumThreads(1)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    selected = args.field or (FIELD if args.art else None)
    ids = [selected] if selected else FIELDS
    use_webp = not args.png and bool(shutil.which("cwebp"))
    entries, files = [], {}
    cached = {}
    if args.reuse:
        manifest = json.loads((OUTPUT / "manifest.json").read_text())
        cached = {entry["field_id"]: entry for entry in manifest["atlases"]}
    model = None
    for field_id in ids:
        name = FIELDS[field_id]
        folder = OUTPUT if field_id == FIELD else OUTPUT / name
        folder.mkdir(exist_ok=True)
        print(f"Field {field_id} {name}", flush=True)
        tiles, words = extract(args.cue, field_id)
        layers, owners = contexts(tiles, words, field_id)
        native = layers[STATIC]
        Image.fromarray(native).save(folder / "native.png")
        if args.extract_only:
            continue
        path = args.art or folder / "generated.png"
        if not path.is_file():
            parser.error(f"Missing imagegen edit {path}. See METHODOLOGY.md.")
        with Image.open(path) as im:
            generated = np.array(im.convert("RGB"))
        inputs = dict(
            generated_sha256=sha(path.read_bytes()),
            source_sha256=sha(native.tobytes()),
            weights_sha256=MODEL_HASH,
            generated_size=list(generated.shape[:2]),
            packets=len(tiles),
            layers=len(layers),
        )
        edit_path = Path(__file__).parent / "corrections" / f"{field_id:04}.json"
        alignment_file = folder / "alignment.json"
        alignment = json.loads(alignment_file.read_text()) if alignment_file.exists() else None
        if alignment:
            if any(alignment[k] != inputs[k] for k in ("source_sha256", "generated_sha256")):
                raise ValueError(f"Stale local alignment for {name}")
            inputs["alignment"] = alignment
        if field_id == 463:
            inputs["match_radius_native_px"] = 18
        if field_id in (723, 724):
            inputs["mist_registration"] = True
        if field_id == 582:
            inputs["restore_switch_labels"] = True
        cutout_matte = hidden_mattes(field_id, words, owners)
        if cutout_matte is not None:
            inputs["cutout_padding"] = "static_rgb_1px"
            inputs["hidden_matte_rgb555"] = cutout_matte
            pairs = list(split_lights(tiles, words))
            if pairs:
                # Exclude fragments spanning different overlap stacks.
                for a, b in pairs:
                    if len({k for j, k, _ in owners if j in (a, b)}) != 1:
                        raise ValueError(f"Ambiguous additive split in {name}")
                inputs["split_light_pairs"] = len(pairs)
        matte = SWITCH_MATTES.get(field_id)
        cutouts = SWITCH_CUTOUTS.get(field_id, ())
        if cutouts:
            inputs["switch_cutouts"] = [list(c) for c in cutouts]
        if matte is not None:
            inputs["switch_matte_rgb"] = matte
        edit = json.loads(edit_path.read_text()) if edit_path.is_file() else None
        if edit:
            if any(edit[k] != inputs[k] for k in ("source_sha256", "generated_sha256")):
                raise ValueError(f"Recheck {edit_path} against the new source or generated image")
            for patch in edit.get("patches", []):
                if sha((folder / patch["file"]).read_bytes()) != patch["sha256"]:
                    raise ValueError(f"Patch image differs from {edit_path}")
        cached_entry = reuse_entry(cached.get(field_id), inputs, edit, use_webp)
        if cached_entry:
            entry, planes = cached_entry
            entries.append(entry)
            files.update(planes)
            continue
        if model is None:
            model, device = load_model(args.weights)
        restored = restore(layers, model, device)
        if inputs.get("restore_switch_labels"):
            restore_switch_labels(layers, restored)
        registered, report = register(native, generated, restored[STATIC], alignment=alignment,
                                      radius=inputs.get("match_radius_native_px"),
                                      mist=inputs.get("mist_registration", False))
        report.update(inputs)
        if edit:
            report["correction"] = edit
        motion_reference = None
        if alignment and "phase_alignment" in alignment:
            previous = alignment["phase_alignment"]
            if previous is not None:
                for key in ("source_sha256", "generated_sha256"):
                    if previous[key] != inputs[key]:
                        raise ValueError(f"Stale animation alignment for {name}")
            motion_reference, _ = register(native, generated, restored[STATIC], alignment=previous,
                                           radius=inputs.get("match_radius_native_px"),
                                           mist=inputs.get("mist_registration", False))
        art = paint(tiles, layers, owners, restored, registered, edit, folder, matte, cutouts,
                    motion_reference=motion_reference)
        if matte is not None:
            intact = Layer(parameter=1, state=1)
            Image.fromarray(layers[intact]).save(folder / "intact-native.png")
            Image.fromarray(art[intact]).save(folder / "intact-hd.png")
        material, reference = pack_cells(tiles, words, owners, art, cutout_matte=cutout_matte)
        Image.fromarray(art[STATIC]).save(folder / "registered.png")
        (folder / "registration.json").write_text(json.dumps(report, indent=2))
        entry, planes = encode(field_id, material, reference, use_webp)
        entry["registration"] = report
        entries.append(entry)
        files.update(planes)
    if entries:
        package(entries, files, args.port, use_webp)


if __name__ == "__main__":
    main()

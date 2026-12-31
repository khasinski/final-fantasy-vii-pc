# Midgar HD material workflow

## What worked in Parasite Eve

I compared the October 25–28 and November 5–6 Parasite Eve Codex session notes with
`docs/HD_BACKGROUNDS.md` and the authoring files below in the sibling
`parasite-eve-pc/docs/assets/` tree. The first door experiments changed details
between poses. The later animated pack used one fixed generated view and
restored the moving regions from the original phases.

1. **Compose at native coordinates.** Follow `hd-poc/export.py` and
   `hd-animated/prepare.py`. Track each packet's original texels, position,
   depth, visibility and phase separately. Distinguish active art from padding.
   M010 had a 320×240 picture inside 336×240 storage. Stretching across the
   padding displaced the whole picture.
2. **Edit one full view.** The built-in imagegen prompt in
   `hd-animated/generate_anchors.js` fixes the camera, perspective, object
   outlines, lighting, crop, margins and text. Add surface detail inside existing
   forms. A second view can guide material finish only. Keep the raw edit and
   prompt. Independently generated tiles or poses can introduce seams and flicker.
3. **Register and reject drift.** `hd-animated/register_anchors.py` normalizes
   the edit to 4× and matches at native size with CLAHE, SIFT and a 0.72 distance
   ratio. Fit one affine transform with RANSAC at 1.5 native pixels. Require
   at least 12 inliers, singular values between 0.85 and 1.18, and maximum
   corner displacement below 14% of the diagonal. Feather uncovered borders into
   the source restoration over eight HD pixels. Check landmarks visually too.
   A global fit cannot guarantee each painted line coincides with the walkmesh.
4. **Preserve depth and motion.** `hd-animated/assemble_sources.py` uses
   RealESRNet_x4plus for native contexts. It locks broad lighting once per view
   with a Gaussian σ of 16 HD pixels and an RGB gain of (source + 8)/(edit + 8)
   clamped to 0.4–2.5. Use the union of native phase changes, dilated by one
   pixel with a common inward feather. Protect sparse occluders, hidden material
   and glyphs using their own sources. Native packets control coverage, STP,
   timing and palette changes. `hd-poc/pack.py` slices the result and stores a
   separate nearest-neighbour RGB555 reference for every original packet.
5. **Audit the camera before extending.** For narrow views, PE marks the
   missing side strips cyan and asks imagegen to continue only those strips.
   `hd-widescreen/prepare.py` registers the result to the reviewed HD center
   using SIFT (0.65 ratio) and a similarity fit with RANSAC. Require ≥30 inliers,
   ≥65% support, p95 ≤2 HD pixels, absolute off-diagonal term ≤0.02 and complete
   coverage inside the two-pixel guard. Restore the original center byte for
   byte. Only the new sides ship, with distinct backdrops, depth-sorted foreground
   and controller-gated extensions where required. Check camera extremes,
   occlusion, phase transitions and unchanged 4:3 presentation separately.

## FF7 adaptation

The pack covers 54 USA Disc 1 field IDs with 53 distinct static images around
reactors 1 and 5 and Sectors 4, 5, 7 and 8. The timed escape reuses the reactor rooms in
reverse. Movies, 3D objects and battle scenes are separate.

- 116–119 cover md1stin, md1_1, md1_2 and nrthmk.
- 120–125 cover nmkin_1, elevtr1 and nmkin_2 through nmkin_5.
- 126–132 cover southmk1, southmk2 and smkin_1 through smkin_5.
- 133–137 cover md8_1 through md8_4 and md8brdg. The escape reaches
  md8_4 first, so numeric order differs from play order.
- 138–143 cover cargoin, tin_1 through tin_4 and the rootmap display.
  The cyan door strips and blank display in static views have separate
  animation layers. Keep those areas in the source edit.
- 144–146 cover mds7st1 through mds7st3 at the train graveyard and station.
- 147 and 781 use identical station packets and colors. Reuse the mds7st32
  edit for mds7st33, keeping both field keys. Direct start of 781 loads its
  atlas but yields black captures with both settings. Check the scene in context.
- 148–155 cover mds7_w1 through mds7_w3, mds7, mds7_im, 7min1 and both
  Seventh Heaven interiors.
- 156–160 cover mds7plr1, mds7plr2 and pillar_1 through pillar_3.
- 161–165 and 167 cover the three train tunnels and 4sbwy_1, 4sbwy_2 and
  4sbwy_4. Field 166 needs a 4-bit texture decoder.
- 170 and 172 cover mds5_5 and mds5_3. Fields 168, 169 and 171 use
  separate 32×32 layers outside the current atlas format.

Keep the rectangle spanned by the original 16×16 bg1 packets, translating
only the working canvas. The control room is 624×400,
the elevator is 384×256 and the exit is 320×240. In md1_1 the camera can
slide a 426-pixel 16:9 window across 512 pixels. Narrow cutaways retain
their black margins. The current atlas contract cannot display outpainting
where the engine submits no sprites.

Use one imagegen edit per field. Normalize it to 4×, register at native scale
and check landmarks again at 4× against the nearest-neighbour reference.
The registration report records both the raw image size and fit residuals.
The edit supplies static surfaces. Recover occlusion boundaries, hidden
samples, switched objects and each lighting phase from their native sources.
Split overlaps by parameter, state, blend mode and per-pixel depth order.
Keep matching texels identical across phases. Separate light planes stay
on black for runtime blending. Native masks still determine transparency.

For the tall shots in mds7plr2, pillar_1 and pillar_2, center the native
image on a black square before editing (784, 640 and 640 pixels per side).
Ask imagegen to preserve the black bars. Crop the result back to the original
aspect ratio before saving `generated.png` and running registration. This
keeps the top and bottom of the pillar in frame.

Each plane has 16 columns of 68×68 cells in original packet order. Replicate
two pixels on all sides and zero-fill the last row after the last packet.
The 1,280 cells of md1_1 remain 752 base packets followed by 528 foreground
and animated packets. A WebP and its reference PNG share one field key.

## Correct a foreground edge

The loader allows only atlas files and manifest.json. Each atlas entry embeds
its registration report, including source and edit hashes, the global fit and
any local correction. The runtime reads the baked pixels. The full report
and raw edits stay beside the field in the private build directory.

For nmkin_4, the native depth contour covered nearly every pixel of the
front railing. Restoring that entire contour softened both rails. The recipe
in `corrections/0124.json` aligns the sharp material before packet slicing.
Coordinates are in pixels at 4× from the top left. Each strip anchor is
`[destination_x, destination_y, source_x, source_y]` relative to `origin_4x`.
The original foreground depth selects the strip. Neither the packet geometry
nor the reference pixels move.

The corresponding catwalk in smkin_4 uses its own anchors and edit hash in
`corrections/0131.json`. Check the railing against the depth mask for
each room, even where the architecture repeats.

For broken joints, keep the cropped edit inputs, imagegen prompts and output
PNGs privately with the field. Each `crop_4x` lists x, y, width and height in
the aligned scene. In each region, `from` points in the private patch map to
`to` points in that crop. An inward feather blends only inside the mask.
The source and patch hashes must match before the builder can apply the recipe.
Inspect corners, both crossbars, and overlaps with actors before signing off.

## Reproduce locally

Run from the repository root. Keep all private inputs and outputs under
`build/hd-poc/` except the original disc and model. The builder uses Python
with uv for NumPy, OpenCV, Pillow, Torch and Spandrel. Install cwebp for
lossless WebP or use `--png` for a combined PNG. Override the local defaults
with `--cue` and `--weights` as needed.

1. Run `python3 tools/hd_backgrounds/build_poc_pack.py --extract-only`.
2. For each field, use built-in imagegen on `native.png` and keep the original
   aspect ratio and crop. Store `generated.png` and `prompt.txt` beside it.
   The original field 117 stays in `build/hd-poc/`. Other rooms live in
   `build/hd-poc/<field_name>/`. Rebuilds reuse the raw edits.
3. Run `python3 tools/hd_backgrounds/build_poc_pack.py`. Inspect
   each `registered.png` and `registration.json` before using the ZIP.
   Use `--reuse` for iterative edits with the same disc and packing algorithm.
   It checks the input report, correction and both output hashes before reusing
   an entry. Rebuild without this flag after changing the algorithm or disc.
   Passing `--field 117` produces a single-room ZIP in place of the mission pack.
4. Run `uv run --python 3.13 --with numpy --with pillow tools/hd_backgrounds/test_poc.py -v`.
   Set `FF7_TEST_HD_GPU=1` for 4× widescreen on/off replays. These start
   each map independently via `FF7_START`. They check upload keys and visible
   changes, leaving camera movement and seamless transitions for playtesting.
   During transitions the loader needs the live `g_FieldCurrentMap` because
   `Savemap.current_location_id` can still refer to the previous room.
   The CLI test copies the existing native executable to a temporary portable
   install and deliberately corrupts only that install's reference at the end.
5. Run `python3 tools/hd_backgrounds/serve_poc.py --port 8765`. The catalog is
   at `/api/mods/hd-backgrounds/latest`. The existing C client can also use
   `/api/mods/upscale/latest`. Both point at the same flat ZIP. Launch with
   `FF7_HD_SERVER=http://127.0.0.1:8765` for the Graphics menu or add
   `--download-backgrounds` to the game command.

## Interpreting the GPU check

The test samples eight consecutive video fields per setting. It reports how
many captures have more than 5% nonblack pixels and compares the closest
visible pair, at most one video field apart. HD must change more than 5% of
the screen and more than 25% of pixels visible in either frame. This accounts
for the blank area of the route monitor and narrow fields with black margins.
For tin_1 through tin_4 it also checks for newly exposed cyan door strips.
In southmk2 and 4sbwy_1 the test looks for cyan and blue fringes respectively.
For those two rooms, switch 1 covers the solid matte. Use its intact state
as the context at the edge and restore each phase at full weight over the
matte. Extend the mask to the canvas edge without feathering toward padding.
The two `intact-*.png` previews show state 1, while `native.png` is still
the original static edit target.
The red alarm in tin_2 through tin_4 can flash at different times between
runs. Among equally close frame pairs the test selects the closest mean
brightness, so a flash is less likely to be compared with a dark frame.

A pass establishes that the expected atlas was loaded and changed the scene.
It does not certify flicker-free presentation. On the local Metal build, some
4× captures of the reactor core and train graveyard were black or contained
only a sprite with either setting. Investigate display buffer selection and
capture timing before attributing black frames to the atlas.

For the private comparison of the core, use the incoming gateway from 124.
The destination is (−90, −900), triangle 0, direction 0, previous field 124.
Both images in `nmkin_5/porownanie.html` are actual field 702 captures.
The separate `trasa.html` compares full canvases, without actors,
effects or camera clipping. Both pages are local review artifacts outside
the distribution ZIP.

# Disc 1 HD material workflow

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

The 0.5.1 baseline covered 54 USA Disc 1 field IDs with 53 distinct static images around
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
  4sbwy_4. Field 166 uses 4-bit textures.
- 170 and 172 cover mds5_5 and mds5_3. Fields 168, 169 and 171 use
  separate 32×32 layers outside the current atlas format.

### Expanding beyond the baseline

The current list is in `field.py` and the private `manifest.json`. Keep the
expected packet counts in `test_poc.py` independent of the atlas decoder.
The decoder reads 4-bit and 8-bit indexed texels and 16-bit direct color.
The 16×16 packets of fields with 32×32 layers can be packed separately.
Those additional layers still use native textures.

### Large fields

Version 0.49.0 expands the 675-field USA pack to 683. Keep 16 columns
through packet 1920. Above that count use the smallest width that fits
the field in 120 rows. A 68-pixel cell gives 8160 pixels per plane and
16320 pixels for a combined PNG. Preserve row-major packet order and both
gutters. Deduplication would require a run-time packet-to-cell table.

| Columns | Field IDs |
| --- | --- |
| 17 | 665 |
| 18 | 579, 701, 742 |
| 19 | 428, 745, 748 |
| 21 | 502 |

These eight entries require the GPU file loader's `UploadSpriteAtlas`
width check to allow 21 columns. The private `psyz-wide-atlas.patch`
in the output directory contains the tested change. Older clients reject
those entries and use native tiles. The GPU already addresses each cell
by its linear index and uses the decoded image width for source rows.
The in-memory loader and software backend retain their original limits.

Keep regional previews separate from USA entries. The original Japanese
Disc 1 has field tables for ONNA_1, ONNA_3, ONNA_6, XMVTES and FALLP
where the USA DAT files are stubs. Read those sectors with the JP header.
For ONNA_1 preserve the two red door cutouts using switches 1 and 2,
state 1. For ONNA_3 and ONNA_6 use switch 1, state 2. PAL field 787
(FRCYO2) uses the same static edit as 345 with its own PAL packets.
The field key alone cannot distinguish regional variants.

Use the full native rectangle in 16:9. For extremely wide panoramas such
as Costa del Sol, add temporary solid black bars above and below the source
before the edit and crop them away before registration. Record the crop
in `crop.txt` as x, y, width, height. Keep a single edit when two native
composites match byte for byte. Extract their owners and phases separately.
Two nearly identical pairs also reuse a common camera edit. TRACKIN supplies
the edit for TRACKIN2 and FSHIP_4 supplies FSHIP_42. Check the original
geometry and run registration against each variant's own composition.

For ELEOUT the only unswitched packets are opaque black. Use state 1 of
each opaque switch in draw order as the anchor. Keep the switched owners
and additive light sources independent. TUNNEL_6 has six blank MIM sectors
on USA Disc 1. Its complete MIM on USA Discs 2 and 3 matches TUNNEL_4.
The Disc 1 decoder checks the packet table and all remaining compressed
bytes before using that copy.

TRNAD_1 and TRNAD_3 have a single isolated packet far to the left.
On the working canvas, leave one empty cell between it and the main scene.
Only the empty gap is removed. Preserve every cell at its original index.
For TRNAD_1, ZCOAL_1 and ZCOAL_3, use the first opaque switch pose to
fill the holes in the static edit target. Retain the original stationary
texels, including opaque black, and all independent animation packets.

The timber lattice in `mtcrl_5` repeats every 53×59 native pixels. Search for
both SIFT neighbors within 18 pixels on each axis to avoid matching identical
joints one bay away. Keep the 0.72 ratio and the normal affine gates. At 4×
require at least three accepted matches in each of eight regions (two columns,
four rows). Store the search radius with the registration.

LIFE and LIFE2 share a dim green gradient. For these two fields use a SIFT
contrast threshold of 0.01. At 4× combine CLAHE grids of 8×8, 4×12 and 8×24.
Exclude the outer 48 pixels and detections within eight pixels of another
match. Require support in all three horizontal bands. The 0.72 descriptor
ratio, affine limits and 4× error bounds still apply.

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

Each plane uses 68×68 cells in original packet order. Replicate
two pixels on all sides and zero-fill the last row after the last packet.
The 1,280 cells of md1_1 remain 752 base packets followed by 528 foreground
and animated packets. A WebP and its reference PNG share one field key.

## Check cutout seams at 8×

In md1_1, four rooftop fans share switch 2. Each state has 24 packets with
the same 1,831 covered native pixels. The housing underneath is complete.
At 8×, bilinear filtering of the 4× material reaches across the cutout
inside a cell. Zeroing all hidden RGB draws a dark staircase around the fan.
The replicated two-pixel cell gutter only protects the outside of the cell.

For md1_1 and md1_2, copy the registered static RGB into the first hidden
HD sample around each opaque packet before adding gutters. Use the same
scene coordinates for both phases. Only word zero receives this padding.
Where a nearer static packet hides a solid placeholder in a deeper packet,
copy the same static material over that placeholder as well. These colors
are green (0x03E0) in md1_1 and red (0x001F) in md1_2. Leave opaque black
(0x8000), the reference plane and additive light layers unchanged. md1_2
uses additive animation and has similar cutouts at static depth boundaries.
The manifest records `cutout_padding` and `hidden_matte_rgb555` for cache validation.

Apply the same one-sample padding to all fields, including the early
Midgar rooms. A lossless material can be unpacked to 64×64 cell cores
and passed to `finish_cells` with the original packet owners, words and
registered image. Check that the only changed samples were transparent
or occluded and that the reference hash matches exactly. Rebuild from
source if the static scene itself contains a visible placeholder.
Detect placeholders only under nearer stationary pixels. Some palettes
use a muted fill instead of a primary color. In MKT_MENS all 17,119
hidden samples use 0x7F40. At 8× check the left edge of the table with
the boxing gloves for a cyan line. Scope these additional colors by
field in `FIELD_FILL_COLORS` and verify their counts from the disc.
Never replace a color across the entire scene.

For visible key colors
covered by a switch, record the parameter, intact state and RGB in
`SWITCH_CUTOUTS`. Intersect the color with the switch coverage so matching
colors in signs, lights and painted surfaces elsewhere remain intact.
Check the registered result at the boundary and compare both poses.
Inspect the native base and the active switch side by side before tagging
a color. The cyan TV lettering in 174, the red doors in 216 and 219,
switch 2 in 407 and the green OFF legend in 582 are visible artwork.
In 582 keep the one-pixel strokes of both labels inside the display
and check the green OFF and yellow ON samples in the decoded ZIP.
The four train cars (139–142) use switch 6, state 16 for the closed
door underlay. Keep all four animated poses and check the cyan strips
at 8×, including the upper and lower corners of the door. In 127 check
the diagonal bridge handrail for a one-sample cyan stair-step.

Check 8× widescreen GPU captures across multiple cycles. Compare both
switched poses and the base pose of the lower fan in field 117. In field
118 inspect the diagonal stair edge and foreground steelwork. The atlas
test also checks the exact hidden RGB ring and the unmodified coverage.

Keep genuine holes in additive effects black. Four fields split a single
steady light into complementary packets at the same position and depth.
There are 4 pairs in 186, 1 in 418, 40 in 506 and 71 in 507. For these
pairs, a bilinear sample can straddle two packets and produce a dark
staircase between the beams. Continue each fragment one HD sample into
its partner using the partner's material. Require a fully covered tile,
the same overlap stack, STP throughout, no overlap and no animation.
The `split_light_pairs` count invalidates stale cached materials.
Check the diagonal where the yellow and blue beams meet above the arcade
cabinet in `games_2`. Preserve the reference plane byte for byte.

## Correct registration and foreground edges

The loader allows only atlas files and manifest.json. Each atlas entry embeds
its registration report, including source and edit hashes, the global fit and
any local correction. The runtime reads the baked pixels. The full report
and raw edits stay beside the field in the private build directory.

### Local registration

Keep the accepted recipe in `alignment.json` beside each edited view.
It binds the source and imagegen hashes to the registration parameters.
For sparse scenes, combine native SIFT candidates from different contrast
grids and reject repeated detections within two pixels before RANSAC.
The optional `color` pass also checks individual RGB channels and a
2× view. Return all detections to native coordinates and discard duplicate
locations across channels and scales. The independent 4× check stays
separate and uses luminance.
After the global fit, estimate forward and reverse DIS optical flow on
the full static scene at 1× or 2×. Downweight inconsistent vectors and
large jumps. Smooth the correction, limit motion to six native pixels,
and reject unstable gradients. Remap the validity mask with the image.
Only the material moves. The native reference, packet geometry, animation
masks, and camera stay unchanged.

For views with residual lighting or shape drift, `structure_sigma` restores
the low-frequency difference between the RealESRNet source and the edit.
Keep the edit's fine texture and clamp the correction to 48 levels per
channel. Use the independent 4× check after local correction. For the
complete USA pack, the download test requires at least 35 native inliers
and 12 independent matches within six HD pixels per field. The median
distance of those accepted 4× matches must be below 1.2 HD pixels in
the full pack from 1.0.56 onward.
This measures the static registration before painting animated layers.
Always inspect the final layers
in the game as well, especially around doors and moving occluders.

When the restoration shifts an edge, `native_weight` lets the disc raster
contribute up to 75% of the low-frequency anchor. The generated view
still supplies high-frequency texture. Inspect the downsampled result
against the original, including any areas without feature matches.

For switched scenes, `phase_alignment` records the previous registration
recipe. A null value selects the original global fit. Rebuild that fit
from the same two hashed inputs. Preserve it wherever any opaque pose
differs from the base and feather the transition over two native pixels.
Keep the phase's own restoration inside the switch. Recheck stationary
colors in the decoded ZIP and compare the edges during playback.

### Shop fronts and direction signs

The `signs_v1` corrections use the same source and edit hashes as the
depth strips. At Kalm, keep the restored strokes inside each of the three
boards and exclude moving pixels. The original inscriptions are too small
to transcribe reliably. At Gold Saucer, store the imagegen lettering sheet
privately as `gldgate/destinations.png`. Project its nine words into the
15 original floor quadrilaterals in `corrections/0497.json` before slicing.
Supersample the edges, then mix in the local lighting. Portal switches
introduce slight dithering over the text. Keep the print identical for
differences up to four RGB555 steps and retain larger changes in the
native switch. Check every destination at the in-game camera angle.

On LIFE and LIFE2, restore the broad luminance of the mist before the
independent check. The `mist_light` recipe smooths the luminance difference
at 2.4 HD pixels and limits the change to 12 levels. It preserves the thin
central ray and leaves the color and fine grain of the registered edit.

### Foreground corrections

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
   Set `FF7_TEST_HD_GPU=1` for 4× widescreen on/off replays. Use
   `FF7_TEST_HD_SCALE=8` for 8× and `FF7_TEST_HD_FIELDS=117,118` to
   limit the replays while still checking the whole ZIP. Set
   `FF7_TEST_HD_BINARY` to test a separate client with wide atlas support.
   The test uses engines under `build/native/versions` unless overridden
   with `FF7_ENGINE_DIR`. These replays start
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

The full pack exceeds 2 GiB. Keep the ZIP seekable and use unsigned 32-bit
offsets for the game's miniz reader. Python normally switches to ZIP64 at
2 GiB. The builder disables that switch and fails if the archive outgrows
the classic format. Serve the ZIP in chunks and test the complete download
with the native installer after each change to the archive format.

## Interpreting the GPU check

The test normally samples eight consecutive video fields per setting.
For Battle Square (502) the two camera pans can start a second apart.
Sample the approach every six fields, identify the arena by its red
ring and pink trenches, and match the vertical position of the ring
before the battle swirl. Compare the original frames without warping.
In HYOU5_2 (665), sample twelve timestamps twenty fields apart and
match the lighting phase at the same timestamp. Capture MD_E1 (742)
around video field 420, before the camera moves to the next scene.
For the three climbing shots (689, 692 and 694), sample 23 timestamps
13 video fields apart. Among the closest pairs prefer similar exposures
with detail in both views so the test avoids comparing whiteouts.
The ladder shot in LAS0_2 (745) can temporarily use a narrower viewport.
Sample fifteen timestamps ten fields apart. In every test, retain only
frame pairs with both images at the requested 16:9 dimensions.
For other scenes compare the closest visible pair, at most one video
field apart. A visible capture has more than 5% nonblack pixels.
In every scene HD must change more than 5% of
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

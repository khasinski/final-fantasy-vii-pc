# Architecture

```
src/PREVIEWS + src/common + src/retail -> host C11 compiler -> original game
src/host + src/port                                         -> what the PS1 did
third_party/psyz (PsyZ, SDL3)                               -> the SDK of the PS1
```

The original modules are compiled as they are, repaired for a 64-bit host. There is no
PS1 compiler, linker script or emulated CPU, and no code is read from the disc.

## Modules

The PS1 had one executable and 318 programs (overlays) that took turns at three
addresses: 0x800A0000 (field, battle, world map, minigames), 0x801B0000 (battle effects,
start and end of a battle) and 0x801D0000 (menus). Here all 319 are linked into one
program. `src/modules.txt` lists the sources of each.

- **Names.** Many modules have functions and variables of the same name. The build
  includes `src/namespaces/<module>.h` before every source, which gives such names the
  module as a prefix (`magic_reito__MagicDrawIce`).
- **Loading.** The game still loads the file of a module from the disc.
  `HostOverlayLoaded` (`src/host/overlay.c`) recognizes it by size and checksum, gives all
  variables of the module their first values again, and fills the arrays that the sources
  leave to the disc.
- **Entries.** Where the game jumps to an address of a module, the lists in
  `src/overlays/<module>.inc` give the function. `tools/port/gen_overlays.py` writes them.
- **State.** The build puts the objects of a module between two marks
  (`src/host/module.c`), so its variables are known. Those that several modules declare
  are listed as `STATE`.

## Data of the disc

The port reads game assets from the player's disc images. The README includes a
gameplay screenshot. `src/assets/<module>.inc` says
which arrays come from the file of the module and at which offset. Everything else is
read by the original code through libcd of PsyZ, from the player's image.

## Discs

`src/port/discs.c` knows the images of the three discs and tells them apart by the name of
their main program. The game's own screen (`DSCHANGE_WaitDiskLoop`) asks for a disc with
`HostDiscFind` and puts it in with `HostDiscInsert`; then the game checks the drive as after
a real change. Without the image the screen waits for a button, as the original.
`disc_picker.c` shows the window for choosing files; `settings.txt` keeps their paths. The
options change the disc with `HostDiscChange` (`cd.c`), which refuses while the game reads:
all files but the movies are at the same places on the three discs. One
module, Super Nova, is only on disc 3 (`LAST_DISC` in `gen_overlays.py`).

## Memory

- `PSX_RAM(address)`: 2 MB for the load buffers that the game keeps at fixed addresses.
- `PSX_SCRATCHPAD(offset)`: the scratchpad, larger than on the PS1.
- `HostWord` / `HostPtr`: a pointer in 32 bits, for files that the game relocates in place.
- `g_HostPacketPool` and `HOST_PACKETS`: packets of the GPU have a 16-byte header here, so
  their buffers are larger.

## Drawing, sound, input

PsyZ implements libgpu, libgte, libspu, libcd, libetc, libpad and the memory card on SDL3.
The driver for music and sound effects (AKAO) and the GTE sequences are code of the
game; the GTE instructions go through `include/inline_c.h` to the GTE of PsyZ. A list of
packets is drawn before `DrawOTag` returns, so there is never one to interrupt:
`BreakDraw` returns NULL.

## Options menu

`OptionsRun` (`src/port/options.c`) is called after every blank. When the player wants the
menu it stops the clock and the sound of PsyZ and stays there until the menu closes, so
the game does not notice. `menu_art.c` unpacks the game's own `INIT/WINDOW.BIN` and draws
the frames, letters and hand on a picture in memory, in the window colors that the player
chose in Config. `window_picture.c` puts that picture over the window. `settings.c` has the
table of the settings, their file and what each does to PsyZ.

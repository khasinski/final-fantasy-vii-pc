# FF7 Save Editor (`ff7-save-editor`)

Cross-format Final Fantasy VII Save Editor written in Rust (`eframe` / `egui` + `rfd` + `clap` + `gilrs`), matching the tech stack of `ffx-save-editor`.

## Supported Formats

- **`final-fantasy-vii-pc` host memory card folders** (`bu00/`, `bu10/` with `BASCUS-94163FF7-S01`..`S15`, `BESCES-00867/00868/00869/00900FF7-S*`, `BISLPS-00700/01057FF7-S*`)
- **PlayStation 1 Memory Card images** (`.mcr`, `.mcd`, `.srm`, `.mc`, `.gme`, 128 KiB, full directory + XOR checksum handling for DuckStation, RetroArch, Mednafen, ePSXe, and real hardware)
- **Final Fantasy VII PC 1998 / Steam** (`save00.ff7`..`save09.ff7`, 15 slots × 4340 bytes)
- **Single-slot `.mcs` and raw 4340-byte `SaveWork` files**

Uses the exact FF7 CRC-16/CCITT checksum algorithm (`SaveCalcChecksum` from `src/PREVIEWS/overlays/savemenu/savemenu.c`).

## Build

```bash
cd save-editor
cargo build --release
```

## GUI Mode

```bash
./target/release/ff7-save-editor            # auto-discovers ff7-pc & DuckStation cards
./target/release/ff7-save-editor PATH       # opens a card folder, .mcr/.mcd, or save00.ff7
```

- Styled after FF7's classic 4-corner gradient window (live preview of the save's own `menu_color`!).
- Supports mouse, keyboard (`Tab` / `Shift+Tab` tabs, `Cmd/Ctrl+S` save, `Cmd/Ctrl+Z` undo), and gamepad (`gilrs`: `L1`/`R1` tabs, `Start` save, `Square` undo).
- Automatic English / Polish language selection (`sys-locale`), switchable in the top bar.
- Automatic backups (last 40 versions) before every overwrite, with one-click restore.
- Drag & drop `.mcr`, `.mcd`, `.ff7`, or card folders onto the window.

## CLI Mode

```bash
# List built-in location warp presets
ff7-save-editor presets

# Inspect a card folder, .mcr card, or PC save00.ff7
ff7-save-editor inspect memory-cards/bu00 --slot 0

# Edit Gil, GP, party stats, limits, PHS, items, materia (recalculates CRC16)
ff7-save-editor edit memory-cards/bu00 --slot 0 --gil 9999999 --heal --max-party --master-materia

# Warp to any curated location preset
ff7-save-editor warp memory-cards/bu00 --slot 0 --preset gold-saucer

# Bidirectional conversion between ff7-pc card dir, PS1 .mcr, FF7 PC save00.ff7, and raw 0x10F4
ff7-save-editor convert Mcd001.mcr ./memory-cards/bu00 --slot 0 --dst-slot 0 --format card --region usa
ff7-save-editor convert ./memory-cards/bu00 ./save00.ff7 --slot 0 --dst-slot 0 --format pc
ff7-save-editor convert ./save00.ff7 ./card.mcr --slot 0 --dst-slot 0 --format mcr --region pal

# JSON export / import
ff7-save-editor export-json memory-cards/bu00 save.json --slot 0
ff7-save-editor import-json save.json memory-cards/bu00 memory-cards/bu00 --slot 0
```

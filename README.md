# Final Fantasy VII

A native PC port of *Final Fantasy VII*, built from the original game code of
[our decompilation](https://github.com/khasinski/final-fantasy-vii-decomp) with
[our PsyZ fork](https://github.com/khasinski/parasite-eve-psyz). It is an early
alpha. See [what has been tested](docs/STATUS.md) before starting a playthrough.

[Download the latest build](https://github.com/khasinski/final-fantasy-vii-pc/releases) · [Report an issue](https://github.com/khasinski/final-fantasy-vii-pc/issues)

![Cloud stepping through the green-lit station gate in Midgar](docs/images/md1_1-hd.png)

*Midgar station gate (`md1_1`), captured in-game at 4× in 16:9 with the experimental HD
background pack. The pack is separate and is not included in the downloads.*

## Play

You need your own **USA CUE/BIN or CHD images** (SCUS-94163, 94164 and 94165). Game data is
not included. Keep each CUE file next to its BIN file.

Extract the entire archive. Open `Final Fantasy VII.app` on macOS 15+ (Apple Silicon)
or run `final-fantasy-vii-pc` on Windows (x86-64) or Linux (x86-64 or ARM64).
The Windows and Linux builds are experimental. The Linux builds target Ubuntu 24.04
and require `libcurl.so.4`.

Choose the CUE or CHD files, all three at once if you have them. The game remembers
them. You can also pass a disc image on the command line.

```sh
./final-fantasy-vii-pc "Final Fantasy VII (USA) (Disc 1).cue"
```

Pass `--portable` or place an empty `portable.txt` beside the executable (beside the
`.app` on macOS) to keep settings, memory cards, optional HD packs and crash reports
in a local `userdata` folder.

The discs change by themselves; the screen that asks for the next one stays for a second.
The game finds the others when their names differ only in the number (`Disc 1`, `Disc 2`),
or when all CUE files are in one folder. If a disc is missing when the story needs it, the
game asks for its file. The page Discs of the options shows the three discs, chooses other
files and puts another disc in.

**Keys:** arrows move, `D` Circle (confirm), `X` Cross (cancel, run), `S` Triangle
(menu), `Z` Square, `Q`/`R` L1/R1, `W`/`E` L2/R2, `Enter` Start, `Backspace` Select,
`F4` fullscreen. A gamepad works as well.

**Escape** (on a gamepad the Guide button, or both sticks pressed) stops the game and
opens the options: resolution up to 8x, antialiasing, precise 3D, model texture filtering,
16:9 widescreen, 60 Hz frame interpolation, HD font, HD model textures (`FF7_HD_MODELS` or
`hd-models/`), upscaled FMV frames (`FF7_FMV_DIR` or `fmv/`), dithering, fullscreen, keys and
gamepad bindings (including customizable Hold/Toggle fast forward), analog stick run threshold,
auto-run, skip intro, skip movies, random encounter rate, fast summons, save anywhere, volume,
game speed, discs. The choices are kept in `settings.txt` of the preferences folder.

Memory cards are folders, `bu00` for slot 1 and `bu10` for slot 2, in `memory-cards`
of the preferences folder (`~/Library/Application Support/Final Fantasy VII PC` on
macOS). `FF7_CARDS` names another place.

## Build

Requires Git, Python 3 for the development tools, CMake 3.21 or newer and a C11
compiler (Clang or GCC, 64-bit).

```sh
git submodule update --init third_party/psyz
git -C third_party/psyz submodule update --init external/SDL
cmake -S . -B build/native -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build/native --parallel
```

CMake applies the patches of `patches/psyz` to the submodule.

See [CONTRIBUTING.md](CONTRIBUTING.md), [architecture](docs/ARCHITECTURE.md),
[conventions](docs/CONVENTIONS.md) and [code organization](docs/CODE_ORGANIZATION.md).

## License

[AGPL-3.0](LICENSE), as the decompilation. PsyZ and SDL have their own licenses in
`third_party/psyz`.

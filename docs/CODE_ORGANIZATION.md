# Code organization

| Path | Contents |
| --- | --- |
| `src/PREVIEWS/` | executable, menus and other modules whose sources serve all versions of the decompilation |
| `src/common/battle/`, `src/common/field/` | battle and field |
| `src/retail/` | world map, minigames, battle effects (`magic/` shared, `magic_<name>/` data of one) |
| `src/modules.txt` | the sources of each module |
| `src/assets/` | arrays that come from the disc, by hand |
| `src/namespaces/`, `src/overlays/` | written by `tools/port`, committed |
| `src/host/` | modules, memory, movies, disc image and SDK functions that PsyZ does not have |
| `src/port/` | `main`, change of discs, options menu, settings, memory card folder, hooks for tests |
| `include/host/` | the interface of `src/host` for the game |
| `patches/psyz/` | changes to PsyZ that the pinned version does not have |
| `tests/port/` | tests of CTest |
| `tools/port/` | development tools; `data/` has the PS1 addresses of the symbols |

The directory names of the sources are those of the decompilation, so that a file is easy to
find there.

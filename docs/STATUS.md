# What is known to work

A full playthrough has yet to be verified. The checks in this table ran on macOS
on Apple Silicon with the USA discs, using disc 1 unless otherwise indicated.

| Part | Checked |
| --- | --- |
| Start | Logos, title, new game, opening movie, first field, first battle and the way back |
| Fields | All 702 fields of disc 1 entered one by one with random buttons and AddressSanitizer: no error |
| Battles | Formations 0 to 1019 in the same way |
| Magic and enemy skills | The pictures of the effects one by one with AddressSanitizer; a few dozen by eye, among them Titan, Neo Bahamut and Knights of the Round |
| Discs 2 and 3 | The change from 1 to 2, 1 to 3, 2 to 3 and 2 to 1: at the start of a game and by a command put into the script of a field for the test. A missing disc. Choosing several files at the first start and in the options, and changing the disc there in a field and during a movie; the window of the system for choosing files was answered by the test, not clicked. Eight of the last battles and eight late fields of disc 3 with random buttons and AddressSanitizer; Super Nova from start to end by eye |
| World map | Walking and the main menu; random buttons |
| Minigames | Motorcycle, chocobo race, both snowboard versions, Fort Condor, submarine and Speed Square start and take random buttons |
| Menus | Item, Magic, Materia, Equip, Status, Order, Limit, Save |
| Memory card | Save, Continue and load |
| Options menu | Every page, binding a key, the file and leaving the game, with AddressSanitizer. The picture settings compared on the graphics card in a battle; a field, the world map and the chocobo race at 4x with antialiasing and precise 3D. Not with a gamepad |
| Sound | Music in the fields, in battle, on the world map and in the minigames, measured in recordings, not heard by a person |

## Alpha release checks

The four v0.1-alpha archives passed a headless startup test with USA disc 1.
Each build reached the first field and ran to the 12,000 video field limit.
The macOS build ran on Apple Silicon. Both Linux builds ran in Ubuntu 24.04
containers, and the Windows x86-64 build ran under Wine 9. The signed macOS app
also downloaded and verified the experimental HD pack from a local server.

## Not done or not checked

- **The story of discs 2 and 3.** No change of discs has been reached by playing. Most of
  their movies have not been watched.
- **A window.** The tests run without one. Speed, keyboard, gamepad and sound from the
  speakers have not been tried much.
- **Other systems.** Interactive play on Windows and Linux still needs testing.
- **The minigames to their end,** the shops, PHS, the menu for names and the ending.
- **Other versions of the game.** Only the USA one is supported.

## Known faults

- GPU captures at 4× intermittently show black frames on fields 118, 122, 123 and
  125, even with HD backgrounds disabled. The cause is still under investigation.
- 21 numbers of fields have no map on disc 1. Two fields (277 and 283) can jump to one of
  them, 114, when they are entered without the story before them; the game then ends.
- Formations 16 to 19, 1001 to 1004 and some others are empty and read outside the table
  of the stages. They look unused, which has not been proved.
- `effects.py` still lists 18 numbers: gaps in the tables, second parts of effects that need
  the first one, Super Nova (32:143), which needs disc 3 and battle 924, and Exit, which the test shows without its
  action. That Exit ends a battle has not been checked.

## Differences from the PlayStation

Where the original reads or writes past the end of a table, the port does what was meant
or nothing. The comments in the sources say so in each place. What can be seen or heard:

- A model blinks with its own face when a model before it was left out.
- A song starts when it is ordered, not up to 4 ms later.

## Tests

`ctest --test-dir build/native` runs the tests of the host layer. With `FF7_DISC` set when
CMake is run it also changes to discs 2 and 3 if they are beside it, starts a field, the world map, a battle and the chocobo race, and
goes through the options menu. `PSYZ_HEADLESS=1` draws in software and ignores the
resolution, antialiasing and precise 3D; `PSYZ_HEADLESS=gpu` uses the graphics card.
`tools/port/places.py` and `tools/port/effects.py` make the long checks above.

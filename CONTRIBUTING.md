# Contributing

This is a native C11 project. Keep the behavior and the data formats of the game,
and improve the code for modern hosts. There is no byte-match requirement: matching
work belongs in the decompilation. The sources were taken from it once, at the commit
in `src/UPSTREAM`, and are repaired in place since. Later fixes and names of the
decompilation are taken over by hand when they are useful here.

1. Build, and build a second time with `-DFF7_SANITIZE=ON` in `build/asan`.
2. `ctest --test-dir build/native --output-on-failure`. Set `FF7_DISC` to the CUE file
   when configuring to include the tests that start the game.
3. After adding, removing or resizing a variable that several sources share, or a row
   of `src/assets`:

   ```sh
   python3 tools/port/objects.py
   python3 tools/port/namespaces.py
   python3 tools/port/gen_overlays.py <checkout of the decompilation with a USA build>
   ```

4. Check changed behavior in the game. These run without a window or sound:

   ```sh
   export FF7_DISC="/path/to/Final Fantasy VII (USA) (Disc 1).cue"
   tools/port/shots.sh start 1900 60 8       # pictures in build/start.png
   python3 tools/port/guard_commons.py build/asan && cmake --build build/asan
   python3 tools/port/effects.py 2:0:53      # spells; each effect on its own
   python3 tools/port/places.py field 116:200
   python3 tools/port/places.py battle 0:1023:4
   ```

   `src/port/main.c` lists the variables that choose the start, the buttons and the
   pictures.

Never commit or publish data of the discs. That includes the pictures and logs in
`build/`.

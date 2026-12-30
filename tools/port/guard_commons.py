#!/usr/bin/env python3
"""guard_commons.py <build directory with FF7_SANITIZE>: makes AddressSanitizer watch variables without a value.

The sources share variables that are only declared (-fcommon); the sanitizer cannot put anything between these. This
writes <build>/commons.c with a real definition of each, larger than needed, and closes the rest of it at the start.
CMake uses the file when it exists. Run it again after a variable got another size, and before that delete the file.
"""
import subprocess
import sys
from pathlib import Path

build = Path(sys.argv[1]).resolve()
objects = [str(p) for d in build.glob("CMakeFiles/game_*") for p in d.rglob("*.o")]
size, defined = {}, set()
for i in range(0, len(objects), 400):
    for line in subprocess.run(["nm", "-g", *objects[i:i + 400]], capture_output=True, text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] == "C":
            size[parts[2][1:]] = max(size.get(parts[2][1:], 0), int(parts[0], 16))
        elif len(parts) == 3 and parts[1] in "TDSB":
            defined.add(parts[2][1:])
names = sorted(n for n in size if n not in defined)
with (build / "commons.c").open("w") as f:
    f.write("#include <stddef.h>\n#include <stdio.h>\nvoid __asan_poison_memory_region(void const volatile*, size_t);\n")
    for n in names:
        room = (size[n] + 7 & ~7) + 64
        f.write(f"__attribute__((nocommon, aligned(32), no_sanitize(\"address\"))) unsigned char {n}[{room}];\n")
    f.write("static const struct { unsigned char* p; size_t size, room; } s_All[] = {\n")
    for n in names:
        f.write(f"    {{{n}, {size[n]}, {(size[n] + 7 & ~7) + 64}}},\n")
    f.write("};\n__attribute__((constructor)) static void Close(void) {\n    size_t i;\n\n"
            "    for (i = 0; i < sizeof(s_All) / sizeof(s_All[0]); i++) {\n"
            "        __asan_poison_memory_region(s_All[i].p + s_All[i].size, s_All[i].room - s_All[i].size);\n    }\n"
            "    fprintf(stderr, \"guard: %p\\n\", (void*)s_All[0].p);\n}\n")
(build / "commons.txt").write_text("".join(f"{n} {size[n]}\n" for n in names))
print(len(names), "variables")

#!/bin/sh
# shots.sh <name> <first> <step> <count>: runs the game without a window and puts pictures of the fields first,
# first + step, ... in build/<name>.png. Variables as for run.sh; SECONDS_LIMIT ends a run that hangs.
cd "$(dirname "$0")/../.." || exit 1
name=$1 first=$2 step=$3 count=$4
last=$((first + step * (count - 1)))
mkdir -p "build/shots/$name"
rm -f "build/shots/$name"/c.*.ppm
FF7_FRAME_LIMIT=$((last + 1)) FF7_CAPTURE="shots/$name/c" FF7_CAPTURE_AT=$(seq -s, "$first" "$step" "$last") \
    FF7_TRACE_OVERLAYS=1 tools/port/run.sh "${SECONDS_LIMIT:-55}" > "build/shots/$name/log.txt" 2>&1
echo "exit $?"
grep -v ConfigureVSync "build/shots/$name/log.txt" | tail -"${LINES_SHOWN:-12}" | cut -c1-200
python3 tools/port/sheet.py "build/$name.png" $(ls "build/shots/$name"/c.*.ppm | sort -t. -k2n)

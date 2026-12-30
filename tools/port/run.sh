#!/bin/sh
# run.sh [seconds]: starts the game without a window or sound and ends it after some seconds (default 40). The
# variables of src/port/main.c choose pictures and buttons. FF7_DISC must name the CUE file. The game runs in build/,
# where it also keeps its memory cards.
cd "$(dirname "$0")/../../build" || exit 1
exec perl -e 'alarm shift; exec @ARGV' "${1:-40}" env ASAN_OPTIONS=detect_odr_violation=0:halt_on_error=0 SDL_AUDIODRIVER=dummy PSYZ_HEADLESS="${PSYZ_HEADLESS:-1}" \
    "${FF7_BUILD:-native}/final-fantasy-vii-pc"

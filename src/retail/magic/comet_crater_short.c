//! PSYQ=3.3 CC1=2.6.3

#define CRATER_FADE_FRAMES 10
#define CRATER_START_SCALE 2048
#define CRATER_GROWTH(frame) ((frame) * 4608 / 10)
#include "comet_crater.c"

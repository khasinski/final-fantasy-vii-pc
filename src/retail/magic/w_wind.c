//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

// w_wind, White Wind: enemy skill 3

#define SPARKLE_SIZE 128
#define SPARKLE_BUFFER g_MagicPrimBuffer
#define SPARKLE_DRAG 2 // sixteenths of its speed in each frame
#include "sparkle_draw.c"

#define SPARKLE_SCALE_MIN 0x400
#define SPARKLE_SCALE_RANGE 3072
#define SPARKLE_SPEED_MIN 200
#define SPARKLE_SPEED_RANGE 600
#define SPARKLE_HITS_ALL
#include "sparkle_update.c"

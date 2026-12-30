//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

#define SPARKLE_SIZE 256
#define SPARKLE_BUFFER g_BattlePrim
#define SPARKLE_DRAG 3 // sixteenths of its speed in each frame
#include "sparkle_draw.c"

#define SPARKLE_SCALE_MIN 0x100
#define SPARKLE_SCALE_RANGE 768
#include "sparkle_update.c"

#define SPARKLE_SOUND SFX_RESIST
#include "sparkle_spawn.c"

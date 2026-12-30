//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "beam_basis.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR targetPos; // of a beam and its sparks: the yaw in vy, which nothing uses
    s16 scale;
    s16 pad16;
    s16 length;
    s16 index; // of a spark: its phase
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicSightEffect;

extern MagicSightEffect g_BattleEffectSlots[];

// The beams of search, all at the same scale: here the model of the odd ones is the narrower one. The sparks play two
// animations.
#define BEAM_WIDTH(index) 0x3000
#define BEAM_YAW_SHIFT 5
#define SPARK_START(spark) ((spark)->index = 0)
#include "search_sight.c"

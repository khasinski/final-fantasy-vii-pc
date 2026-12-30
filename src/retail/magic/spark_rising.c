//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define SPARK_LAST_FRAME 16
#define SPARK_FADE_FRAME 10

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 size;
    s16 pad16[5];
} HOST_SLOT MagicSparkEffect;

extern MagicSparkEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSpark;

// Slows down along the ground and gets faster upwards.
void MagicDrawSpark(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;
    u8 level;

    if (effect->frame >= SPARK_FADE_FRAME) {
        level = 0x80 - (effect->frame - SPARK_FADE_FRAME) * 21;
    } else {
        level = 0x80;
    }
    g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = level;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= SPARK_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 3;
        effect->velocity.vy += effect->velocity.vy >> 3;
        effect->velocity.vz -= effect->velocity.vz >> 3;
        effect->frame++;
    }
}

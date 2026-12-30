//! PSYQ=3.3 CC1=2.6.3

#include "bolt.h"

#ifndef SPARK_SCALE
#define SPARK_SCALE 0x2000
#endif

extern SpriteRenderDesc g_MagicBoltSpark;
// The count at the head of the sprite's data. Read as its frameCount, the code does not match.
s32 g_MagicBoltSparkFrames;

void MagicDrawBoltSpark(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;

    g_MagicBoltSpark.frameIndex = effect->frame >> 8;
    BattleSetBillboardMatrix(&effect->pos, SPARK_SCALE, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBoltSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame += 256;
        if (effect->frame >> 8 >= g_MagicBoltSparkFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

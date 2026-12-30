//! PSYQ=3.3 CC1=2.6.3
#include "sekika.h"

extern SpriteRenderDesc g_MagicSpark;
s32 g_MagicSparkFrames;
SpriteRenderDesc g_MagicDust;

#define SPARK_EFFECT MagicStoneEffect
#include "orbit_spark.c"

// The dust of the broken rock plays the same animation as the sparks.
void MagicDrawDust(void) {
    MagicStoneEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x3000, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 20;
        effect->frame++;
        if (effect->frame == g_MagicSparkFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

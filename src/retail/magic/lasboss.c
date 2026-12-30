//! PSYQ=3.3 CC1=2.6.3
#include "lasboss.h"

#define FLASH_FRAMES 60

extern SpriteRenderDesc g_MagicSpark;

// Red light that dies away, white at first.
void MagicDrawFlash(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;
    s16 level = (FLASH_FRAMES - effect->frame * 3) * 4;

    if (level < 0) {
        level = 0;
    }
    g_BattlePrim = BattleAddScreenFlash((s16)((FLASH_FRAMES - effect->frame) * 4), level, level);
    if (!g_BattlePaused) {
        if (++effect->frame == FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSpark(void) {
    MagicLasbossEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == SPARK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

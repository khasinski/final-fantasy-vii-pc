//! PSYQ=3.3 CC1=2.6.3

#include "shot.h"

extern SpriteRenderDesc g_MagicOrb;
extern SpriteRenderDesc g_MagicSpark;
extern SpriteAnim* g_MagicSparkAnimations[];

// A disc of light in one of seven colours that spreads, brightest halfway.
void MagicDrawOrb(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->size, 0);
    g_MagicOrb.frameIndex = effect->picture;
    g_MagicOrb.color.r = g_MagicOrb.color.g = g_MagicOrb.color.b = (rsin(effect->frame << 7) * 80) >> 12;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->size += 0x180;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == 16) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSpark(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicSpark.frameIndex = effect->frame;
    g_MagicSpark.frames = g_MagicSparkAnimations[effect->picture];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >= g_MagicSparkAnimations[effect->picture]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "jibaku2.h"

#define DARKEN_RAMP_FRAMES 20
#define DARKEN_FRAMES 40

SpriteRenderDesc g_MagicBurst;
SpriteAnim* g_MagicBurstFrames[BURST_KINDS];

// Darkens the stage and lights it again. Its frames also count while the battle is paused.
void MagicUpdateDarkness(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;

    if (effect->frame == 0) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0x1000, DARKEN_RAMP_FRAMES);
    }
    if (++effect->frame == DARKEN_FRAMES) {
        BattleStartStageFade(0, DARKEN_RAMP_FRAMES);
        effect->startFrame = EFFECT_DONE;
    }
}

// The explosions fly away and are larger.
void MagicDrawBurst(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->kind == BURST_EXPLOSION ? 0x3000 : 0x2000, 0);
    g_MagicBurst.frames = g_MagicBurstFrames[effect->kind];
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->kind == BURST_EXPLOSION) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        }
        if (++effect->frame == g_MagicBurstFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

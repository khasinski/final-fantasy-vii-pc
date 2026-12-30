//! PSYQ=3.3 CC1=2.6.3

#include "breath.h"

// A cloud around the target.
void MagicDrawCloud(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicCloud.frameIndex = effect->frame;
    g_MagicCloud.color.r = g_MagicCloud.color.g = g_MagicCloud.color.b = effect->shape == 4 ? 0x40 : 0x60;
    g_MagicCloud.frames = g_MagicCloudAnimations[effect->shape];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCloud, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicCloudAnimations[effect->shape]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A puff that leaves the mouth of the caster.
void MagicDrawPuff(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    VECTOR scale; // prepared but never used

    scale.vx = effect->speed;
    scale.vy = scale.vz = 0x4000;
    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicPuff.frameIndex = effect->shape;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >> 1 == g_MagicPuffAnimation.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

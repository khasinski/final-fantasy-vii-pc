//! PSYQ=3.3 CC1=2.6.3

#include "ball.h"

extern SpriteRenderDesc g_MagicCharge;

// Arcs of lightning around the place where the ball will start.
void MagicDrawCharge(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 5) {
        g_MagicCharge.color.r = g_MagicCharge.color.g = g_MagicCharge.color.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 10) {
            g_MagicCharge.color.r = g_MagicCharge.color.g = g_MagicCharge.color.b = 128;
        } else {
            frame -= 10;
            if (frame < 5) {
                g_MagicCharge.color.r = g_MagicCharge.color.g = g_MagicCharge.color.b = -(frame * 128) / 5 + 128;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicCharge.frameIndex = effect->frame % 12;
    BattleSetBillboardMatrix(&effect->pos, 0x1000, effect->depthBias);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCharge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Gather light for fifteen frames, then start a ball for every target.
void MagicUpdateCharge(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    MagicBallEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCharge)];
        BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[BALL_PART], &child->pos);
        child->depthBias = -g_BattleModels[effect->caster].collisionRadius;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), 0x13F);
    }
    if (effect->frame == 15) {
        MagicAnimationRegister(effect->target, effect->caster, 0, MagicAttachTarget);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStart(s32 targetMask, s32 caster) {
    MagicBallEffect* effect;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateCharge)];
    effect->target = targetMask;
    effect->caster = caster;
}

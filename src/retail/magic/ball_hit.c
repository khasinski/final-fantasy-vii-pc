//! PSYQ=3.3 CC1=2.6.3

#include "ball.h"

extern BattleSpriteDesc g_MagicBallRing;
extern SpriteRenderDesc g_MagicBallLightning;

// A turning ring of sixteen lights: 5 frames in, 15 frames bright, 5 frames out.
void MagicDrawBallRing(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    SVECTOR unused; // the original reserves this space
    MATRIX rotation;
    s32 frame = effect->frame;
    s32 angle;
    s32 i;

    if (frame < 5) {
        g_MagicBallRing.r = g_MagicBallRing.g = g_MagicBallRing.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 15) {
            g_MagicBallRing.r = g_MagicBallRing.g = g_MagicBallRing.b = 128;
        } else {
            frame -= 15;
            if (frame < 5) {
                g_MagicBallRing.r = g_MagicBallRing.g = g_MagicBallRing.b = -(frame * 128) / 5 + 128;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        angle = i << 8;
        pos.vx = (rsin(angle) * 500) >> 12;
        pos.vy = (rcos(angle) * 500) >> 12;
        pos.vz = 0;
        RotMatrixYXZ(&effect->velocity, &rotation);
        ApplyMatrixSV(&rotation, &pos, &pos);
        pos.vx += effect->pos.vx;
        pos.vy += effect->pos.vy;
        pos.vz += effect->pos.vz;
        BattleSetBillboardMatrix(&pos, 0x600, effect->depthBias);
        g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicBallRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->velocity.vx += 0x50;
        effect->velocity.vy += 0x40;
        effect->velocity.vz += 0x50;
        effect->frame++;
    }
}

// Arcs of lightning at the target: 5 frames in, 35 frames bright, 5 frames out.
void MagicDrawBallLightning(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 5) {
        g_MagicBallLightning.color.r = g_MagicBallLightning.color.g = g_MagicBallLightning.color.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 35) {
            g_MagicBallLightning.color.r = g_MagicBallLightning.color.g = g_MagicBallLightning.color.b = 128;
        } else {
            frame -= 35;
            if (frame < 5) {
                g_MagicBallLightning.color.r = g_MagicBallLightning.color.g = g_MagicBallLightning.color.b =
                    -(frame * 128) / 5 + 128;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicBallLightning.frameIndex = effect->frame % 12;
    BattleSetBillboardMatrix(&effect->pos, 0x2000, effect->depthBias);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBallLightning, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Throw the ball, and surround the target with light when it arrives.
void MagicUpdatePair(void) {
    MagicBallEffect* effect = CURRENT_EFFECT;
    MagicBallEffect* child;
    BattleModel* model;
    SVECTOR pos;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBall)];
        model = &g_BattleModels[effect->caster];
        BattleGetPartPosition(effect->caster, model->boneIndices[BALL_PART], &child->pos);
        model = &g_BattleModels[effect->target];
        BattleGetPartPosition(effect->target, model->boneIndices[0], &pos);
        child->velocity.vx = (pos.vx - child->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (pos.vy - child->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (pos.vz - child->pos.vz) / FLIGHT_FRAMES;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_GRAVIDE);
    }
    if (effect->frame == FLIGHT_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBallGlow)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->depthBias = -g_BattleModels[effect->target].collisionRadius;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_GRAVIRA);
    }
    if (effect->frame == FLIGHT_FRAMES) {
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &pos);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBallRing)];
        child->pos = pos;
        child->depthBias = -g_BattleModels[effect->target].collisionRadius;
        child->velocity.vx = child->velocity.vy = child->velocity.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBallRing)];
        child->pos = pos;
        child->depthBias = -g_BattleModels[effect->target].collisionRadius;
        child->velocity.vx = 0;
        child->velocity.vy = 0x400;
        child->velocity.vz = 0;
    }
    if (effect->frame == FLIGHT_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBallLightning)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->depthBias = -g_BattleModels[effect->target].collisionRadius;
    }
    if (effect->frame == FLIGHT_FRAMES) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= FLIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

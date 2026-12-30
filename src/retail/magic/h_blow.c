//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "attack_target.h"
#include "work_types.h"
#include "h_blow.h"

#define BLOW_FRAME 15 // the fist lands
#define BLOW_END 60
#define BURST_FRAMES 15
#define RING_COUNT 3
#define RING_INTERVAL 3
#define RING_FRAMES 10
#define THROWN_FRAMES 20
#define FLAME_SPAWN_FRAMES 5

// The blow throws up a burst, flames and three rings one behind the other. A target that it kills flies away.
typedef struct {
    s16 startFrame; // in MagicUpdateRings: the rings so far
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation; // of the thrown target: its velocity
    SVECTOR offset;   // of the thrown target: from its root to its middle
    s16 scale;
    s16 pad1E;
} HOST_SLOT MagicBlowEffect;

extern MagicBlowEffect g_BattleEffectSlots[];

#define FLAME_RATE 0x200 // a frame, in 1/256

void MagicDrawBurst(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;
    s32 size;

    if (effect->frame >= 0) {
        if (effect->frame >= BURST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicBurst.color = (effect->frame << 12) / BURST_FRAMES;
    }
    if (effect->frame < BURST_FRAMES) {
        size = (((effect->frame << 12) / BURST_FRAMES) << 9) >> 12;
    }
    RotMatrixYXZ(&effect->rotation, &g_MagicBurstWork->matrix);
    g_MagicBurstWork->matrix.t[0] = effect->pos.vx;
    g_MagicBurstWork->matrix.t[1] = effect->pos.vy;
    g_MagicBurstWork->matrix.t[2] = effect->pos.vz;
    g_MagicBurstWork->scale.vx = g_MagicBurstWork->scale.vy = g_MagicBurstWork->scale.vz = size;
    ScaleMatrix(&g_MagicBurstWork->matrix, &g_MagicBurstWork->scale);
    CompMatrix(&g_MagicView, &g_MagicBurstWork->matrix, &g_MagicBurstWork->matrix);
    SetRotMatrix(&g_MagicBurstWork->matrix);
    SetTransMatrix(&g_MagicBurstWork->matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->rotation.vz += 32;
    }
}

void MagicDrawRing(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;
    s32 size;
    s32 level;
    s32 i;

    if (effect->frame >= 0) {
        if (effect->frame >= RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        level = (effect->frame << 12) / RING_FRAMES;
        g_MagicRing.color = level;
    }
    if (effect->frame < RING_FRAMES) {
        level = (effect->frame << 12) / RING_FRAMES;
        for (i = 0; i < 2; i++) {
            level = rsin(level / 4);
        }
        size = (effect->scale * level) >> 12;
    }
    RotMatrixYXZ(&effect->rotation, &g_MagicRingWork->matrix);
    g_MagicRingWork->matrix.t[0] = effect->pos.vx;
    g_MagicRingWork->matrix.t[1] = effect->pos.vy;
    g_MagicRingWork->matrix.t[2] = effect->pos.vz;
    g_MagicRingWork->scale.vx = g_MagicRingWork->scale.vy = g_MagicRingWork->scale.vz = size;
    ScaleMatrix(&g_MagicRingWork->matrix, &g_MagicRingWork->scale);
    CompMatrix(&g_MagicView, &g_MagicRingWork->matrix, &g_MagicRingWork->matrix);
    SetRotMatrix(&g_MagicRingWork->matrix);
    SetTransMatrix(&g_MagicRingWork->matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Three rings in a row, one every third frame.
void MagicUpdateRings(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;
    MagicBlowEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % RING_INTERVAL == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = 0;
        child->pos.vy = -500;
        child->pos.vz = -(effect->startFrame * 300) - 500;
        child->rotation.vx = child->rotation.vy = child->rotation.vz = 0;
        child->scale = 0x200;
        if (++effect->startFrame >= RING_COUNT) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    effect->frame++;
}

void MagicDrawFlame(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;

    g_MagicFlameWork->rotation.vx = effect->rotation.vx;
    g_MagicFlameWork->rotation.vy = 0;
    g_MagicFlameWork->rotation.vz = 0;
    RotMatrixYXZ(&g_MagicFlameWork->rotation, &g_MagicFlameWork->matrix);
    RotMatrixZ(effect->rotation.vz, &g_MagicFlameWork->matrix);
    g_MagicFlameWork->matrix.t[0] = effect->pos.vx;
    g_MagicFlameWork->matrix.t[1] = effect->pos.vy;
    g_MagicFlameWork->matrix.t[2] = effect->pos.vz;
    g_MagicFlameWork->scale.vx = g_MagicFlameWork->scale.vy = g_MagicFlameWork->scale.vz = effect->scale;
    ScaleMatrix(&g_MagicFlameWork->matrix, &g_MagicFlameWork->scale);
    CompMatrix(&g_MagicView, &g_MagicFlameWork->matrix, &g_MagicFlameWork->matrix);
    SetRotMatrix(&g_MagicFlameWork->matrix);
    SetTransMatrix(&g_MagicFlameWork->matrix);
    g_MagicFlame.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicFlameFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnFlames(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;
    MagicBlowEffect* child;
    s32 angle;
    s32 rate;

    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(FLAME_RATE, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlame)];
            angle = rand() & 0xFFF;
            child->pos.vx = (rsin(angle) * 100) >> 12;
            child->pos.vy = ((rcos(angle) * 100) >> 12) - 500;
            child->pos.vz = -500;
            child->rotation.vx = rand() % 128 - 0x240;
            child->rotation.vy = 0;
            child->rotation.vz = angle;
            child->scale = 0x2000;
        }
        if (++effect->frame >= FLAME_SPAWN_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The dead target turns over about its middle, shrinks and is gone in the end.
void MagicUpdateThrown(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (++effect->frame >= THROWN_FRAMES) {
            g_BattleModels[g_MagicTarget].scale = effect->scale;
            g_BattleModels[g_MagicTarget].rootTrans = g_MagicTargetRoot;
            g_BattleModels[g_MagicTarget].rootRot.vz = 0;
            g_BattleModels[g_MagicTarget].specialFlags = g_MagicTargetFlags;
            BattleModelDeactivate(g_MagicTarget);
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->rotation.vx;
        effect->pos.vy += effect->rotation.vy;
        effect->pos.vz += effect->rotation.vz;
        effect->rotation.vy += 30;
        g_BattleModels[g_MagicTarget].rootRot.vz += 0x200;
    }
    g_MagicThrownWork->vector.vx = effect->offset.vx;
    g_MagicThrownWork->vector.vy = effect->offset.vy;
    g_MagicThrownWork->vector.vz = effect->offset.vz;
    RotMatrixYXZ(MODEL_ROTATION(g_MagicTarget), &g_MagicThrownWork->matrix);
    ApplyMatrixSV(&g_MagicThrownWork->matrix, &g_MagicThrownWork->vector, &g_MagicThrownWork->vector);
    g_BattleModels[g_MagicTarget].rootTrans.vx = effect->pos.vx - g_MagicThrownWork->vector.vx + effect->offset.vx;
    g_BattleModels[g_MagicTarget].rootTrans.vy = effect->pos.vy - g_MagicThrownWork->vector.vy + effect->offset.vy;
    g_BattleModels[g_MagicTarget].rootTrans.vz = effect->pos.vz - g_MagicThrownWork->vector.vz + effect->offset.vz;
    g_BattleModels[g_MagicTarget].scale = effect->scale + -effect->scale * effect->frame / THROWN_FRAMES;
    g_MagicShadowMatrix.m[0][0] =
        (g_BattleModels[g_MagicTarget].shadowScaleX * g_BattleModels[g_MagicTarget].scale) >> 12;
    g_MagicShadowMatrix.m[2][2] =
        (g_BattleModels[g_MagicTarget].shadowScaleZ * g_BattleModels[g_MagicTarget].scale) >> 12;
    g_MagicShadowMatrix.t[0] = effect->pos.vx;
    g_MagicShadowMatrix.t[1] = 0;
    g_MagicShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicShadowMatrix, &g_MagicThrownWork->matrix);
    SetRotMatrix(&g_MagicThrownWork->matrix);
    SetTransMatrix(&g_MagicThrownWork->matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicShadow, g_CurrentDb->otShadow, 0, g_MagicPrimBuffer);
}

// Starts the parts of the blow, and throws the target away if it is dead.
void MagicUpdateBlow(void) {
    MagicBlowEffect* effect = CURRENT_EFFECT;
    MagicBlowEffect* child;
    SVECTOR center;

    CompMatrix(&g_BattleWorldView.m, &g_MagicMatrix, &g_MagicView);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == BLOW_FRAME) {
        // The root has the layout of a BattleModelSub. Reached as rootRot of the BattleModel, it gives other code.
        RotMatrixYXZ(&MODEL_ROOT(g_BattleModels[g_MagicCaster])->rot, &g_MagicMatrix);
        BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), g_MagicCasterPos);
        g_MagicMatrix.t[0] = g_MagicCasterPos->vx;
        g_MagicMatrix.t[1] = 0;
        g_MagicMatrix.t[2] = g_MagicCasterPos->vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = 0;
        child->pos.vy = -500;
        child->pos.vz = -500;
        child->rotation.vx = child->rotation.vy = child->rotation.vz = 0;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(g_MagicCasterPos), 0x163);
    }
    if (effect->frame == BLOW_FRAME) {
        BattleEffectRegister(MagicSpawnFlames);
    }
    if (effect->frame == BLOW_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRings)];
        child->startFrame = 0;
    }
    if (effect->frame == BLOW_FRAME) {
        if ((g_BattleKilledTargetMask >> g_MagicTarget) & 1) {
            BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &center);
            g_MagicTargetRoot = g_BattleModels[g_MagicTarget].rootTrans;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateThrown)];
            child->pos = g_BattleModels[g_MagicTarget].rootTrans;
            child->rotation.vx = -(rsin(g_BattleModels[g_MagicCaster].rootRot.vy) * 500) >> 12;
            child->rotation.vy = -500;
            child->rotation.vz = -(rcos(g_BattleModels[g_MagicCaster].rootRot.vy) * 500) >> 12;
            // Original bug: in the axes of the target, x and z would each need both differences. As it is, the middle
            // can be wrong, and the target then jumps aside when it is thrown.
            child->offset.vx = (rsin(g_BattleModels[g_MagicTarget].rootRot.vy) *
                                (center.vx - g_BattleModels[g_MagicTarget].rootTrans.vx)) >>
                               12;
            child->offset.vy = center.vy - g_BattleModels[g_MagicTarget].rootTrans.vy;
            child->offset.vz = (rcos(g_BattleModels[g_MagicTarget].rootRot.vy) *
                                (center.vz - g_BattleModels[g_MagicTarget].rootTrans.vz)) >>
                               12;
            child->scale = g_BattleModels[g_MagicTarget].scale;
            g_MagicTargetFlags = g_BattleModels[g_MagicTarget].specialFlags;
            g_BattleModels[g_MagicTarget].specialFlags |= BATTLE_MODEL_NO_SHADOW;
        } else {
            BattleQueueTargetImpact(g_MagicTarget);
        }
    }
    if (effect->frame == BLOW_END) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicAttachTarget(s32 target, s32 caster) {
    g_MagicTarget = target;
    g_MagicCaster = caster;
    BattleEffectRegister(MagicUpdateBlow);
}

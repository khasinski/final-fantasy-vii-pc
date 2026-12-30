//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define CHARGE_FRAMES 22
#define BURST_FRAMES 7 // only the first three throw sprites
#define SPARK_FLIGHT_FRAMES 8

typedef struct {
    s16 startFrame; // of a spark: its picture
    s16 frame;
    s16 target;
    s16 caster;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 pad1A[3];
} HOST_SLOT MagicBreakEffect;

extern MagicBreakEffect g_BattleEffectSlots[];
extern MATRIX g_MagicBallMatrix;
extern ModelRenderDesc g_MagicBall;
extern SVECTOR g_MagicBallRotation;
extern SVECTOR g_MagicHaloRotation;
extern VECTOR g_MagicHaloScale;
extern SpriteRenderDesc g_MagicSpark;
SpriteRenderDesc g_MagicBurst;

// The ball that grows at the caster's gun, and its halo: the same model again, larger, translucent and turning the
// other way.
void MagicDrawBall(void) {
    MagicBreakEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    VECTOR scale;
    MATRIX view;
    SVECTOR unused[3]; // the original reserves this space

    if (frame < CHARGE_FRAMES) {
        scale.vx = scale.vy = scale.vz = frame * 448 / CHARGE_FRAMES + 64;
        if (!g_BattlePaused) {
            g_MagicBallRotation.vz += 0x280;
            g_MagicHaloRotation.vz -= 0x1C0;
        }
        RotMatrixYXZ(&g_MagicBallRotation, &g_MagicBallMatrix);
        ScaleMatrix(&g_MagicBallMatrix, &scale);
        CompMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m, &g_MagicBallMatrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicBall.flags = 0;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        RotMatrixYXZ(&g_MagicHaloRotation, &g_MagicBallMatrix);
        ScaleMatrix(&g_MagicBallMatrix, &scale);
        CompMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m, &g_MagicBallMatrix, &view);
        ScaleMatrix(&view, &g_MagicHaloScale);
        SetRotMatrix(&view);
        g_MagicBall.flags = MODEL_SEMI_TRANS;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBall, g_CurrentDb->ot - 4, 12, g_MagicPrimBuffer);
        if (frame == CHARGE_FRAMES - 1) {
            BattleScreenFlashIn(1);
            effect->startFrame = EFFECT_DONE;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A spark drawn towards the ball.
void MagicDrawSpark(void) {
    MagicBreakEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < SPARK_FLIGHT_FRAMES / 2) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = frame << 5;
    } else if ((frame -= SPARK_FLIGHT_FRAMES / 2) < SPARK_FLIGHT_FRAMES / 2) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicSpark.frameIndex = effect->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}

// The same sprites burst from the target, away from the caster.
void MagicDrawBurst(void) {
    MagicBreakEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 5) {
        g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = 0x80;
    } else if ((frame -= 5) < 10) {
        g_MagicBurst.color.r = g_MagicBurst.color.g = g_MagicBurst.color.b = -(frame << 7) / 10 + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicBurst.frameIndex = effect->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = effect->velocity.vx * 15 >> 4;
        effect->velocity.vy = effect->velocity.vy * 15 >> 4;
        effect->velocity.vz = effect->velocity.vz * 15 >> 4;
        if (effect->pos.vy > 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePair(void) {
    MagicBreakEffect* effect = CURRENT_EFFECT;
    MagicBreakEffect* child;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX weapon;
    VECTOR start;
    s32 flag;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < 0) {
        // would wait, but nothing starts it below 0
    } else if (frame < CHARGE_FRAMES) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
            child->target = effect->target; // original dead write; MagicDrawBall does not read target
            child->caster = effect->caster;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(effect->caster)), 0x28);
        }
        if (frame < CHARGE_FRAMES - SPARK_FLIGHT_FRAMES) {
            BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[effect->caster].bones[0].m,
                                        &weapon);
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
                offset.vx = offset.vy = 0;
                offset.vz = -(rand() % 1000 + 1000);
                rotation.vx = (rand() & 0x3FF) - 0x200;
                rotation.vy = (rand() & 0x3FF) - 0x200;
                rotation.vz = 0;
                RotMatrixYXZ(&rotation, &matrix);
                // Original bug: the ball is at (0, 0, -180), the sparks gather beside it.
                matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                CompMatrix(&weapon, &matrix, &matrix);
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTrans(&offset, &start, &flag);
                child->pos.vx = start.vx;
                child->pos.vy = start.vy;
                child->pos.vz = start.vz;
                child->velocity.vx = (matrix.t[0] - start.vx) / SPARK_FLIGHT_FRAMES;
                child->velocity.vy = (matrix.t[1] - start.vy) / SPARK_FLIGHT_FRAMES;
                child->velocity.vz = (matrix.t[2] - start.vz) / SPARK_FLIGHT_FRAMES;
                child->startFrame = rand() % 3;
                child->scale = 0x1000;
            }
        }
    } else if ((frame -= CHARGE_FRAMES) < BURST_FRAMES) {
        if (frame == 0) {
            BattleScreenFlashOut(2);
            BattleQueueTargetImpact(effect->target);
        }
        if (frame < 3) {
            for (i = 0; i < 20; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
                BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
                offset.vx = offset.vy = 0;
                offset.vz = -300 - rand() % 500;
                rotation.vx = (rand() & 0x3FF) - 0x200;
                rotation.vy = g_BattleModels[effect->caster].rootRot.vy + (rand() & 0x3FF) - 0x200;
                rotation.vz = 0;
                RotMatrixYXZ(&rotation, &matrix);
                ApplyMatrixSV(&matrix, &offset, &child->velocity);
                child->scale = rand() % 0x800 + 0x800;
                child->startFrame = rand() % 3;
            }
        }
    } else if ((frame -= BURST_FRAMES) >= 15) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

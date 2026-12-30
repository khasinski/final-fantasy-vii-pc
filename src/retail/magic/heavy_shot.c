//! PSYQ=3.3 CC1=2.6.3

#include "heavy_shot.h"

// Heavy Shot (Hvshot): energy gathers at the caster's gun, then hits the target and throws up
// debris and sparks.

#define CHARGE_FRAME 0
#define CHARGE_FRAMES 22
#define HIT_LENGTH 7
#define END_DELAY 15

#define SPARK_FADE_IN_FRAMES 4
#define SPARK_FLIGHT_FRAMES 8

#define PARTICLE_HOLD_FRAMES 14
#define PARTICLE_FADE_FRAMES 8
#define DEBRIS_COUNT 50
#define HIT_SPARK_COUNT 30

typedef struct {
    s16 startFrame; // the particles keep their sprite index (0-2) here
    s16 frame;
    s16 target;
    s16 caster;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 pad1A[3];
} HOST_SLOT MagicHeavyShotEffect;

typedef struct {
    SVECTOR rot;
    SVECTOR spin; // added to rot every frame
} MagicTumble;

extern MagicHeavyShotEffect g_BattleEffectSlots[];
MagicTumble g_MagicDebrisTumble[100]; // one per effect slot

// Two copies of the charge model on the gun, growing and turning against each
// other.
void MagicDrawCharge(void) {
    VECTOR scale;
    MATRIX matrix;
    s32 unused[6]; // the original reserves this space
    MagicHeavyShotEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < CHARGE_FRAMES) {
        scale.vx = scale.vy = scale.vz = frame * 0xE00 / CHARGE_FRAMES + 0x200;
        if (!g_BattlePaused) {
            g_MagicChargeRotation1.vz += 0x280;
            g_MagicChargeRotation2.vz -= 0x1C0;
        }
        RotMatrixYXZ(&g_MagicChargeRotation1, &g_MagicChargeMatrix);
        ScaleMatrix(&g_MagicChargeMatrix, &scale);
        CompMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m, &g_MagicChargeMatrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        g_MagicCharge.flags = 0;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCharge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        RotMatrixYXZ(&g_MagicChargeRotation2, &g_MagicChargeMatrix);
        ScaleMatrix(&g_MagicChargeMatrix, &scale);
        CompMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m, &g_MagicChargeMatrix, &matrix);
        ScaleMatrix(&matrix, &g_MagicChargeScale);
        SetRotMatrix(&matrix);
        g_MagicCharge.flags = MODEL_SEMI_TRANS;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCharge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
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

// A spark drawn into the charge.
void MagicDrawSpark(void) {
    MagicHeavyShotEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < SPARK_FADE_IN_FRAMES) {
        frame *= 32;
        g_MagicSparks[effect->startFrame].r = g_MagicSparks[effect->startFrame].g =
            g_MagicSparks[effect->startFrame].b = frame;
    } else {
        frame -= SPARK_FADE_IN_FRAMES;
        if (frame < SPARK_FLIGHT_FRAMES - SPARK_FADE_IN_FRAMES) {
            g_MagicSparks[effect->startFrame].r = g_MagicSparks[effect->startFrame].g =
                g_MagicSparks[effect->startFrame].b = 128;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer =
        BattleEffectSpriteAdd(&g_MagicSparks[effect->startFrame], g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}

// Tumbles and falls until it fades out or reaches the ground.
void MagicDrawDebris(void) {
    MATRIX matrix;
    VECTOR scale;
    s32 flag;
    MagicHeavyShotEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (effect->frame < PARTICLE_HOLD_FRAMES) {
        g_MagicDebris[effect->startFrame].r = g_MagicDebris[effect->startFrame].g =
            g_MagicDebris[effect->startFrame].b = 128;
        g_MagicDebris[effect->startFrame].code = PRIM_POLY_FT4;
    } else {
        frame = effect->frame - PARTICLE_HOLD_FRAMES;
        if (frame >= PARTICLE_FADE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicDebris[effect->startFrame].r = g_MagicDebris[effect->startFrame].g =
            g_MagicDebris[effect->startFrame].b = -(frame * 128) / PARTICLE_FADE_FRAMES + 128;
        g_MagicDebris[effect->startFrame].code = PRIM_POLY_FT4 | PRIM_TRANS;
    }
    RotMatrixYXZ(&g_MagicDebrisTumble[g_BattleEffectCursor].rot, &matrix);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer =
        BattleEffectSpriteAdd(&g_MagicDebris[effect->startFrame], g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 10;
        g_MagicDebrisTumble[g_BattleEffectCursor].rot.vx += g_MagicDebrisTumble[g_BattleEffectCursor].spin.vx;
        g_MagicDebrisTumble[g_BattleEffectCursor].rot.vy += g_MagicDebrisTumble[g_BattleEffectCursor].spin.vy;
        g_MagicDebrisTumble[g_BattleEffectCursor].rot.vz += g_MagicDebrisTumble[g_BattleEffectCursor].spin.vz;
        if (effect->pos.vy > 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawHitSpark(void) {
    MagicHeavyShotEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < PARTICLE_HOLD_FRAMES) {
        g_MagicHitSparks[effect->startFrame].r = g_MagicHitSparks[effect->startFrame].g =
            g_MagicHitSparks[effect->startFrame].b = 128;
    } else {
        frame -= PARTICLE_HOLD_FRAMES;
        if (frame >= PARTICLE_FADE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicHitSparks[effect->startFrame].r = g_MagicHitSparks[effect->startFrame].g =
            g_MagicHitSparks[effect->startFrame].b = -(frame * 128) / PARTICLE_FADE_FRAMES + 128;
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer =
        BattleEffectSpriteAdd(&g_MagicHitSparks[effect->startFrame], g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePair(void) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX gun;
    VECTOR start;
    s32 flag;
    MagicHeavyShotEffect* effect = CURRENT_EFFECT;
    MagicHeavyShotEffect* child;
    s32 frame;
    s32 i;
    s32 slot;
    s32 rnd;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame >= CHARGE_FRAME) {
            frame -= CHARGE_FRAME;
            if (frame < CHARGE_FRAMES) {
                if (frame == 0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCharge)];
                    child->target = effect->target;
                    child->caster = effect->caster;
                    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(effect->caster)), 0x28);
                }
                if (frame < CHARGE_FRAMES - SPARK_FLIGHT_FRAMES) {
                    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[effect->caster].bones[0].m,
                                                &gun);
                    for (i = 0; i < 2; i++) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
                        offset.vx = offset.vy = 0;
                        offset.vz = -(rand() % 1000 + 1000);
                        rot.vx = (rand() & 0x3FF) - 0x200;
                        rot.vy = (rand() & 0x3FF) - 0x200;
                        rot.vz = 0;
                        RotMatrixYXZ(&rot, &matrix);
                        // Bug of the original: the charge is at (0, 0, -180), the sparks gather beside it.
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                        CompMatrix(&gun, &matrix, &matrix);
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTrans(&offset, &start, &flag);
                        child->pos.vx = start.vx;
                        child->pos.vy = start.vy;
                        child->pos.vz = start.vz;
                        child->velocity.vx = (matrix.t[0] - start.vx) / SPARK_FLIGHT_FRAMES;
                        child->velocity.vy = (matrix.t[1] - start.vy) / SPARK_FLIGHT_FRAMES;
                        child->velocity.vz = (matrix.t[2] - start.vz) / SPARK_FLIGHT_FRAMES;
                        rnd = rand();
                        child->scale = 0x1000;
                        child->startFrame = rnd % 3;
                    }
                }
            } else {
                frame -= CHARGE_FRAMES;
                if (frame < HIT_LENGTH) {
                    if (frame == 0) {
                        BattleScreenFlashOut(2);
                        BattleQueueTargetImpact(effect->target);
                        for (i = 0; i < DEBRIS_COUNT; i++) {
                            slot = BattleEffectRegister(MagicDrawDebris);
                            child = &g_BattleEffectSlots[slot];
                            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
                            offset.vx = offset.vy = 0;
                            offset.vz = -100 - rand() % 200;
                            rot.vx = (rand() & 0x7FF) - 0x400;
                            rot.vy = g_BattleModels[effect->caster].rootRot.vy + (rand() & 0x7FF) + 0x400;
                            rot.vz = 0;
                            RotMatrixYXZ(&rot, &matrix);
                            ApplyMatrixSV(&matrix, &offset, &child->velocity);
                            child->scale = rand() % 0x1800 + 0x800;
                            child->startFrame = rand() % 3;
                            g_MagicDebrisTumble[slot].rot.vx = rand() & 0xFFF;
                            g_MagicDebrisTumble[slot].rot.vy = rand() & 0xFFF;
                            g_MagicDebrisTumble[slot].rot.vz = rand() & 0xFFF;
                            g_MagicDebrisTumble[slot].spin.vx = rand() % 150 + 50;
                            g_MagicDebrisTumble[slot].spin.vy = rand() % 150 + 50;
                            g_MagicDebrisTumble[slot].spin.vz = rand() % 150 + 50;
                        }
                        for (i = 0; i < HIT_SPARK_COUNT; i++) {
                            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitSpark)];
                            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
                            offset.vx = offset.vy = 0;
                            offset.vz = -500 - rand() % 300;
                            rot.vx = (rand() & 0x7FF) - 0x400;
                            rot.vy = g_BattleModels[effect->caster].rootRot.vy + (rand() & 0x7FF) + 0x400;
                            rot.vz = 0;
                            RotMatrixYXZ(&rot, &matrix);
                            ApplyMatrixSV(&matrix, &offset, &child->velocity);
                            child->scale = rand() % 0x1800 + 0x800;
                            child->startFrame = rand() % 3;
                        }
                    }
                } else {
                    frame -= HIT_LENGTH;
                    if (frame >= END_DELAY) {
                        effect->startFrame = EFFECT_DONE;
                    }
                }
            }
        }
        effect->frame++;
    }
}

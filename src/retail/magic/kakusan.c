//! PSYQ=3.3 CC1=2.6.3
#include "kakusan.h"
#include "targets.h"

// A scattered beam: twenty rays of dashes that run outwards, a line through their middle and a glowing ball at the
// muzzle, while sparks burst around the targets.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR angles;
    s16 step; // of a ray: index in g_MagicRaySteps
    s16 kind; // of a ray: enum MagicRayKind
    s16 length;
    s16 pad1A[3];
} HOST_SLOT MagicBeamEffect;

#define BEAM_FRAMES 40
#define FADE_START 33
#define RAY_COUNT 20
#define SHORT_DASH_STEPS 20
#define LONG_DASH_STEPS 12
#define REPEATED_STEPS 4 // the last ones, when the dashes have come to the end of the ray
#define ATTACK_FRAMES 50

// Both rays get equally long.
enum MagicRayKind {
    RAY_SHORT_DASHES,
    RAY_LONG_DASHES,
    RAY_KINDS,
};

extern MagicBeamEffect g_BattleEffectSlots[];
extern s16* g_MagicRaySteps[RAY_KINDS];

// The light on the ground under the muzzle.
void MagicDrawGlow(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX transform;
    MATRIX rotation;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        transform.m[i][0] = transform.m[i][1] = transform.m[i][2] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)transform.t, &flag);
    transform.m[0][0] = transform.m[1][1] = transform.m[2][2] = 0x2000;
    MulMatrix(&transform, &g_BattleWorldView.m);
    RotMatrixYXZ(&effect->angles, &rotation);
    MulMatrix(&transform, &rotation);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    g_MagicGlow.color.r = g_MagicGlow.color.g = g_MagicGlow.color.b = g_MagicGlowLevel << 4;
    g_MagicGlow.frameIndex = effect->frame % 3;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= FADE_START) {
            g_MagicGlowLevel--;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRay(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    VECTOR unusedScale; // here the scale is a global, MagicDrawBolt of atomic.c has it in this place
    MATRIX matrix;
    MATRIX unused2; // the original reserves this space
    MATRIX view;
    s16 level = 8;
    s32 steps;

    if (effect->frame >= BEAM_FRAMES - 8) {
        level = BEAM_FRAMES - effect->frame;
    }
    RotMatrix(&effect->angles, &matrix);
    MulMatrix0(&g_MagicBeamMatrix, &matrix, &matrix);
    g_MagicRayScale.vy = effect->length;
    g_MagicRayScale.vx = g_MagicRayScale.vz = 0x3000;
    ScaleMatrix(&matrix, &g_MagicRayScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRay.frames = effect->kind == RAY_SHORT_DASHES ? &g_MagicShortDashes : &g_MagicLongDashes;
    g_MagicRay.frameIndex = g_MagicRaySteps[effect->kind][effect->step];
    g_MagicRay.color.r = g_MagicRay.color.g = g_MagicRay.color.b = level * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicRay, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        steps = effect->kind == RAY_SHORT_DASHES ? SHORT_DASH_STEPS : LONG_DASH_STEPS;
        if (++effect->step == steps) {
            effect->step -= REPEATED_STEPS;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawMuzzle(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX matrix;

    RotMatrixYXZ(&g_MagicMuzzleAngles, &matrix);
    ScaleMatrix(&matrix, &g_MagicMuzzleScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicMuzzle.color = g_MagicMuzzleLevel << 4;
    g_MagicMuzzle.model = g_MagicMuzzleModels[effect->frame % 4];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicFlare.color.r = g_MagicFlare.color.g = g_MagicFlare.color.b = g_MagicMuzzleLevel << 4;
    g_MagicFlare.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlare, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= FADE_START) {
            g_MagicMuzzleLevel--;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Straight to the middle of the targets, once at the start.
void MagicDrawLine(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;

    RotMatrix(&g_MagicLineAngles, &matrix);
    MulMatrix0(&g_MagicBeamMatrix, &matrix, &matrix);
    scale.vx = (g_MagicBeamLength << 12) / 2000;
    scale.vy = scale.vz = 0x4000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicLine.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicLine, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicLineFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

#define SPAWN_AT_MUZZLE(callback)                                                                                      \
    child = &g_BattleEffectSlots[BattleEffectRegister(callback)];                                                      \
    child->pos.vx = effect->pos.vx;                                                                                    \
    child->pos.vy = effect->pos.vy;                                                                                    \
    child->pos.vz = effect->pos.vz;

void MagicUpdateBeam(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    MATRIX matrix; // the first release does not use it yet
#ifndef RETAIL_JP
    SVECTOR offset;
    SVECTOR rotation;
#endif
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        for (i = 0; i < RAY_COUNT; i++) {
            SPAWN_AT_MUZZLE(MagicDrawRay);
            child->length = g_MagicBeamLength * 0x1800 / 2000;
#ifdef RETAIL_JP
            child->angles.vx = rand() % 512 - 256;
            child->angles.vy = rand() % 512 + 768;
#else
            child->angles.vx = rand() % 400 - 200;
            child->angles.vy = rand() % 400 + 824;
#endif
            child->angles.vz = 0x400;
            child->step = rand() % 8;
            child->kind = i % RAY_KINDS;
        }
        SPAWN_AT_MUZZLE(MagicDrawLine);
        SPAWN_AT_MUZZLE(MagicDrawMuzzle);
        SPAWN_AT_MUZZLE(MagicDrawGlow);
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
        child->angles.vx = 0x400;
        child->angles.vy = ratan2(g_MagicTargetPos.vx - effect->pos.vx, g_MagicTargetPos.vz - effect->pos.vz);
        child->angles.vz = 0;
    }
#ifdef RETAIL_JP
    if (effect->frame < BEAM_FRAMES && effect->frame % 2 == 0) {
#else
    if (effect->frame < BEAM_FRAMES) {
#endif
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
#ifdef RETAIL_JP
                child->pos.vx += rand() % 1400 - 700;
                child->pos.vy += rand() % 1400 - 700;
                child->pos.vz += rand() % 1400 - 700;
#else
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = rand() % 400 + 400;
                rotation.vx = rand() % 4096;
                rotation.vy = rand() % 4096;
                rotation.vz = 0;
                RotMatrix(&rotation, &matrix);
                ApplyMatrixSV(&matrix, &offset, &offset);
                child->pos.vx += offset.vx;
                child->pos.vy += offset.vy;
                child->pos.vz += offset.vz;
#endif
                child->kind = 1; // the impact does not read it
            }
        }
    }
    if (effect->frame == BEAM_FRAMES) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleSpawnKeyframeEffectOnUnitScaled(i, 0x3A, 0x1000);
                BattleQueueTargetImpact(i);
            }
        }
        BattlePlaySoundAtActor(0x95, -1, AKAO_PAN_CENTER);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 20);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicBeamEffect* effect;
    SVECTOR direction;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBeam)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    MagicGetTargetCenter(targets, &g_MagicTargetPos);
    direction.vx = g_MagicTargetPos.vx - effect->pos.vx;
    direction.vy = g_MagicTargetPos.vy - effect->pos.vy;
    direction.vz = g_MagicTargetPos.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBeamMatrix);
    g_MagicBeamLength =
        SquareRoot0(direction.vx * direction.vx + direction.vy * direction.vy + direction.vz * direction.vz);
    BattlePlaySoundAtActor(0x131, caster, 0);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0xC00, 10);
}

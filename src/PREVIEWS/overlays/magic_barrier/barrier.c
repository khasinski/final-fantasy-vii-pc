//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Barrier (バリア / Barrier).

// Frame the shell starts to fade and grow, once all of its faces are out.
#define FADE_START_FRAME 17
#define FADE_LAST_FRAME 7
#define FADE_PER_FRAME 0x200
#define SCALE_BASE 0xC00
#define SCALE_PER_FADE_FRAME 0x180

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 pad0;
    SVECTOR pos;
    SVECTOR rot;
    u16 faceIndex; // 0..3, used as MODEL_MIRROR_X | MODEL_MIRROR_Y
    char pad1[6];
} HOST_SLOT BarrierData;

extern BarrierData g_BattleEffectSlots[];

s32 g_BarrierBaseScale;
u8 g_BarrierPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_BarrierBufferPtr;

static void BarrierMainSetup(s32 targetMask, s32 callbackArg);

u8 g_BarrierBorderModel[212] = {
    48, 0, 0, 0, 0, 0, 12, 254, 202, 1, 0, 0, 0, 0, 0, 0, 215, 255, 0, 0, 12, 254, 0, 0, 229, 2, 0, 0, 47, 254, 237,
    255, 194, 2, 0, 0, 242, 255, 42, 254, 194, 1, 0, 0, 242, 255, 237, 255, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 6, 0, 0, 0, 8, 0, 40, 0, 16, 0, 24, 0, 255, 255, 255, 56, 106, 106, 106, 0, 192, 192, 192, 0, 106, 106,
    106, 0, 0, 0, 32, 0, 8, 0, 40, 0, 192, 192, 192, 56, 106, 106, 106, 0, 255, 255, 255, 0, 106, 106, 106, 0, 16, 0,
    24, 0, 0, 0, 32, 0, 192, 192, 192, 56, 106, 106, 106, 0, 192, 192, 192, 0, 106, 106, 106, 0, 8, 0, 16, 0, 40, 0,
    24, 0, 255, 255, 255, 56, 192, 192, 192, 0, 106, 106, 106, 0, 106, 106, 106, 0, 0, 0, 8, 0, 32, 0, 40, 0, 192,
    192, 192, 56, 255, 255, 255, 0, 106, 106, 106, 0, 106, 106, 106, 0, 16, 0, 0, 0, 24, 0, 32, 0, 192, 192, 192, 56,
    192, 192, 192, 0, 106, 106, 106, 0, 106, 106, 106, 0,
};
u8 g_BarrierShieldModel[84] = {
    24, 0, 0, 0, 47, 254, 237, 255, 194, 2, 0, 0, 242, 255, 42, 254, 194, 1, 0, 0, 242, 255, 237, 255, 0, 0, 0, 0, 0,
    0, 32, 0, 0, 0, 0, 0, 2, 0, 0, 0, 8, 0, 0, 0, 16, 0, 0, 0, 63, 63, 63, 48, 63, 63, 63, 0, 212, 212, 212, 0, 8, 0,
    16, 0, 0, 0, 0, 0, 63, 63, 63, 48, 212, 212, 212, 0, 63, 63, 63, 0, 0, 0, 0, 0,
};
SVECTOR g_BarrierBorderPivot = {0, 0, -500, 0};
ModelRenderDesc g_BarrierBorderDesc = {(s32*)g_BarrierBorderModel, 0, 0, 0, 32, 0};
SVECTOR g_BarrierShieldPivot = {0, 0, -500, 0};
ModelRenderDesc g_BarrierShieldDesc = {(s32*)g_BarrierShieldModel, 0, 0, 0, 32, 0};

void* MAGIC_Barrier(s32 targetMask, s32 callbackArg) {
    BarrierMainSetup(targetMask, callbackArg);
    return NULL;
}

// The shell is one quarter drawn four times, mirrored by FaceIndex. The faces
// come in the order 0, 1, 3, 2, so that it grows through adjacent quarters.
static void BarrierRenderBorder(void) {
    MATRIX* matrix;
    VECTOR* scale;
    BarrierData* effect;
    s32 fadeFrame;
    s32 fade;
    s32 faceFlags;

    matrix = (MATRIX*)getScratchAddr(0);
    scale = (VECTOR*)getScratchAddr(8);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fadeFrame = (effect->frame + effect->startFrame) - FADE_START_FRAME;
    if (fadeFrame < 0) {
        scale->vx = scale->vy = scale->vz = (g_BarrierBaseScale * SCALE_BASE) >> 12;
        faceFlags = effect->faceIndex;
        fade = 0;
    } else if (fadeFrame > FADE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
        return;
    } else {
        faceFlags = effect->faceIndex | MODEL_SEMI_TRANS;
        fade = fadeFrame * FADE_PER_FRAME;
        scale->vx = scale->vy = scale->vz =
            (((fadeFrame * SCALE_PER_FADE_FRAME) + SCALE_BASE) * g_BarrierBaseScale) >> 12;
    }

    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&effect->rot, matrix);
    ScaleMatrix(matrix, scale);
    ApplyMatrix(matrix, &g_BarrierBorderPivot, (VECTOR*)matrix->t);

    matrix->t[0] += effect->pos.vx;
    matrix->t[1] += effect->pos.vy;
    matrix->t[2] += effect->pos.vz;

    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);

    g_BarrierBorderDesc.flags = faceFlags | MODEL_DEPTH_CUE;
    g_BarrierBorderDesc.color = fade;
    g_BarrierBufferPtr = BattleModelAddPrims(&g_BarrierBorderDesc, g_CurrentDb->ot, 12, g_BarrierBufferPtr);

    if (g_BattlePaused == 0) {
        effect->frame++;
    }
    return;
}

static void BarrierRenderShield(void) {
    MATRIX* matrix1;
    MATRIX* matrix2;
    VECTOR* scale1;
    VECTOR* scale2;
    BarrierData* effect;
    s32 fadeFrame;
    s32 faceFlags;
    s32 fade;

    matrix1 = (MATRIX*)getScratchAddr(0);
    matrix2 = (MATRIX*)getScratchAddr(8);
    scale1 = (VECTOR*)getScratchAddr(16);
    scale2 = (VECTOR*)getScratchAddr(20);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    fadeFrame = effect->frame + effect->startFrame - FADE_START_FRAME;
    if (fadeFrame < 0) {
        if (effect->frame < 6) {
            scale1->vx = scale1->vy = scale1->vz = (effect->frame * (g_BarrierBaseScale << 9)) >> 12;
        } else {
            scale1->vx = scale1->vy = scale1->vz = (g_BarrierBaseScale * SCALE_BASE) >> 12;
        }

        scale2->vx = scale2->vy = scale2->vz = (g_BarrierBaseScale * SCALE_BASE) >> 12;

        faceFlags = effect->faceIndex;
        fade = 0;
    } else if (fadeFrame > FADE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
        return;
    } else {
        faceFlags = effect->faceIndex | MODEL_SEMI_TRANS;
        fade = fadeFrame * FADE_PER_FRAME;
        scale1->vx = scale1->vy = scale1->vz = scale2->vx = scale2->vy = scale2->vz =
            (((fadeFrame * SCALE_PER_FADE_FRAME) + SCALE_BASE) * g_BarrierBaseScale) >> 12;
    }

    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&effect->rot, matrix1);
    *matrix2 = *matrix1;
    ScaleMatrix(matrix1, scale1);
    ScaleMatrix(matrix2, scale2);
    ApplyMatrix(matrix2, &g_BarrierShieldPivot, (VECTOR*)matrix1->t);
    matrix1->t[0] += effect->pos.vx;
    matrix1->t[1] += effect->pos.vy;
    matrix1->t[2] += effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix1, matrix1);
    SetRotMatrix(matrix1);
    SetTransMatrix(matrix1);

    g_BarrierShieldDesc.flags = faceFlags | MODEL_DEPTH_CUE;
    g_BarrierShieldDesc.color = fade;
    g_BarrierBufferPtr = BattleModelAddPrims(&g_BarrierShieldDesc, g_CurrentDb->ot, 12, g_BarrierBufferPtr);

    if (g_BattlePaused == 0) {
        effect->frame++;
    }
}

static void BarrierAnimationUpdate(void) {
    BarrierData* effect;
    BarrierData* child;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused != 0) {
        return;
    }

    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderBorder)];
        child->startFrame = effect->frame;
        child->faceIndex = 0;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 2) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderBorder)];
        child->startFrame = effect->frame;
        child->faceIndex = 1;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 4) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderBorder)];
        child->startFrame = effect->frame;
        child->faceIndex = 3;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 6) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderBorder)];
        child->startFrame = effect->frame;
        child->faceIndex = 2;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 1) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderShield)];
        child->startFrame = effect->frame;
        child->faceIndex = 0;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 3) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderShield)];
        child->startFrame = effect->frame;
        child->faceIndex = 1;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 5) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderShield)];
        child->startFrame = effect->frame;
        child->faceIndex = 3;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == 7) {
        child = &g_BattleEffectSlots[BattleEffectRegister(BarrierRenderShield)];
        child->startFrame = effect->frame;
        child->faceIndex = 2;
        child->rot = effect->rot;
        child->pos = effect->pos;
    }

    if (effect->frame == FADE_START_FRAME) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }

    effect->frame++;
}

static void BarrierAttachToTarget(s32 target, s32 callbackArg) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(BarrierAnimationUpdate)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
    effect->pos.vx -= (rsin(g_BattleModels[target].rootRot.vy) * g_BattleModels[target].collisionRadius) >> 12;
    effect->pos.vz -= (rcos(g_BattleModels[target].rootRot.vy) * g_BattleModels[target].collisionRadius) >> 12;
    effect->rot = g_BattleModels[target].rootRot;
    effect->target = target;
}

static void BarrierDoubleBufferFlip(void) {
    BarrierData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_BarrierBufferPtr = g_BarrierPrimBuffer[effect->frame];
    effect->frame ^= 1;

    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void BarrierMainSetup(s32 targetMask, s32 callbackArg) {
    g_BarrierBaseScale = 0x3000;
    BattleEffectRegister(BarrierDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 4, BarrierAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), SFX_BARRIER);
}

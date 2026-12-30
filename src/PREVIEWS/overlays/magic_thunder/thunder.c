//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"
#include <libc.h>

// Bolt (サンダー / Thunder), tier 1.

#define MODEL_LIFETIME 16
#define DIM_START_FRAME 8
#define GREY_FULL 0x80
#define GREY_PER_FRAME 0x10

#define BOLT_LIFETIME 16
#define SPARK_START_FRAME 2
#define IMPACT_LIFETIME 9
#define SPARK_LIFETIME 8

// Flags
#define SPARK_FLIP_X 1
#define SPARK_FLIP_Y 2

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    char pad0[8];
    s16 target;
    s16 scale; // 0x1000 is 1.0
    u16 scaleStep;
    u16 flags; // mirror bits of the spark sprite, seeded at random
    s16 depthBias;
    char pad1[2];
} HOST_SLOT ThunderData;

void* g_ThunderBufferPtr;
extern ThunderData g_BattleEffectSlots[];
u8 g_ThunderPrimBuffer[2][MAGIC_PAGE_SIZE];

static void ThunderMainSetup(s32 targetMask, s32 callbackArg);

u32 g_ThunderImpactFrames[37] = {
    0x2023, 5,
    0x00010000, 0x00000140, 0xFF00FFD0, 0x00000000, 0x7808002C, 0x00FF0040,
    0x00010000, 0x00000140, 0xFF00FFD0, 0x00000040, 0x7808002C, 0x00FF0040,
    0x00010000, 0x00000140, 0xFF00FFD0, 0x00000080, 0x7808002C, 0x00FF0040,
    0x00010000, 0x00000140, 0xFF68FFD0, 0x006800C0, 0x7808002C, 0x0097003F,
    0x00020000, 0x00000140, 0xFF68FFF1, 0x000000C0, 0x7808002C, 0x00480020, 0x00000100, 0xFFB0FFF1, 0x000000E0, 0x7808002C, 0x0050001F,
};
u32 g_ThunderSparkFrames[50] = {
    0x2023, 8,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x00000000, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x00000020, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x00000040, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x00000060, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x00000080, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x000000A0, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x000000C0, 0x7888002D, 0x00200020,
    0x00010000, 0x00000140, 0xFFF0FFF0, 0x000000E0, 0x7888002D, 0x0020001F,
};
u8 g_ThunderModel[1300]; // from the disc
// 8bpp TIM + CLUT, uploaded on setup
u32 g_ThunderTexture[16416]; // from the disc
MATRIX g_ThunderModelMatrix = {
    {
        {0},
    },
    {0},
};
ModelRenderDesc g_ThunderModelDesc = {(s32*)g_ThunderModel, MODEL_SEMI_TRANS, 0, 128, 32, 0};
SpriteRenderDesc g_ThunderImpactDesc = {(SpriteAnim*)g_ThunderImpactFrames, {128, 128, 128, 44}, 0, 0};
SpriteRenderDesc g_ThunderSparkDesc = {(SpriteAnim*)g_ThunderSparkFrames, {128, 128, 128, 44}, 0, 0};

void* MAGIC_Thunder(s32 targetMask, s32 callbackArg) {
    ThunderMainSetup(targetMask, callbackArg);
    return NULL;
}

static void ThunderRenderModel(void) {
    MATRIX matrix;
    ThunderData* effect;
    s16 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->frame;
    if (frame < DIM_START_FRAME) {
        g_ThunderModelDesc.color = GREY_FULL;
    } else if (frame < MODEL_LIFETIME) {
        g_ThunderModelDesc.color = GREY_FULL - ((frame - DIM_START_FRAME) * GREY_PER_FRAME);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }

    g_ThunderModelMatrix.m[0][0] = g_ThunderModelMatrix.m[2][1] = effect->scale;
    g_ThunderModelMatrix.m[1][2] = -effect->scale;
    g_ThunderModelMatrix.t[0] = effect->pos.vx;
    g_ThunderModelMatrix.t[1] = effect->pos.vy;
    g_ThunderModelMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_ThunderModelMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_ThunderBufferPtr = BattleModelAddPrims(&g_ThunderModelDesc, g_CurrentDb->ot, 12, g_ThunderBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        effect->scale += effect->scaleStep;
    }
    return;
}

static void ThunderRenderImpact(void) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->pos, 0x2000, effect->depthBias);
    g_ThunderImpactDesc.frameIndex = effect->frame >> 1;
    g_ThunderBufferPtr = BattleSpriteAnimAdd(&g_ThunderImpactDesc, g_CurrentDb->ot, 12, g_ThunderBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame == IMPACT_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void ThunderRenderSpark(void) {
    MATRIX* matrix;
    ThunderData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    matrix = BattleSetBillboardMatrix(&effect->pos, 0x2000, effect->depthBias);
    if (effect->flags & SPARK_FLIP_X) {
        matrix->m[0][0] = -matrix->m[0][0];
    }
    if (effect->flags & SPARK_FLIP_Y) {
        matrix->m[1][1] = -matrix->m[1][1];
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_ThunderSparkDesc.frameIndex = effect->frame;
    g_ThunderBufferPtr = BattleSpriteAnimAdd(&g_ThunderSparkDesc, g_CurrentDb->ot, 12, g_ThunderBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame == SPARK_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void ThunderSpawnBolt(void) {
    ThunderData* child;
    ThunderData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(ThunderRenderImpact)];
            child->pos = effect->pos;
            child->pos.vy = 0;
            child->depthBias = effect->depthBias;
            BattleQueueTargetImpact(effect->target);
            if (effect->frame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(ThunderRenderModel)];
                child->pos = effect->pos;
                child->scale = 0x1000;
                child->pos.vy = 0;
                child->scaleStep = 0x200;
                child->depthBias = effect->depthBias;
            }
        }
        if (effect->frame >= SPARK_START_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(ThunderRenderSpark)];
            child->pos.vx = (effect->pos.vx + rand() % 1000) - 500;
            child->pos.vy = (effect->pos.vy + rand() % 1000) - 500;
            child->pos.vz = (effect->pos.vz + rand() % 1000) - 500;
            child->flags = rand() & (SPARK_FLIP_X | SPARK_FLIP_Y);
            child->depthBias = effect->depthBias;
        }
        effect->frame++;
        if (effect->frame == BOLT_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void ThunderAttachToTarget(s32 target, s32 callbackArg) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(ThunderSpawnBolt)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
    effect->target = target;
    effect->depthBias = -g_BattleModels[target].collisionRadius;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_THUNDER);
}

static void ThunderDoubleBufferFlip(void) {
    ThunderData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_ThunderBufferPtr = g_ThunderPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void ThunderMainSetup(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(g_ThunderTexture, 0, 0, 0);
    BattleEffectRegister(ThunderDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 2, ThunderAttachToTarget);
}

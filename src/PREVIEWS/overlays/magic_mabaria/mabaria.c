//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// MBarrier (マバリア / MBarrier).

// Scale before g_MabariaBaseScale is applied: 0.25, growing to just under 4.0.
#define GROWTH_TOTAL 0x3BFF
#define SCALE_BASE 0x400

// Fade is the GTE depth cue toward SetFarColor, black here, reaching 0xE00 on
// frame 15. Drawn semi-transparent and blended additively, so black vanishes.
#define MABARIA_LIFETIME 16
#define FADE_START_FRAME 8
#define FADE_PER_FRAME 0x200

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot;
    s16 target;
    char pad[0xA];
} HOST_SLOT MabariaData;

s32 g_MabariaBaseScale;
s32 g_MabariaBaseFade;
extern MabariaData g_BattleEffectSlots[];

u8 g_MabariaPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_MabariaBufferPtr;

static void MabariaMainSetup(s32 targetMask, s32 callbackArg);

u8 g_MabariaModel[1756]; // from the disc
ModelRenderDesc g_MabariaModelDesc = {(s32*)g_MabariaModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 32, 0};

void* MAGIC_MBarrier(s32 targetMask, s32 callbackArg) {
    MabariaMainSetup(targetMask, callbackArg);
    return NULL;
}

static void MabariaRenderShell(void) {
    MabariaData* effect;
    s32 growth;
    MATRIX matrix;
    s32 fade;
    VECTOR scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    growth = effect->frame * GROWTH_TOTAL / MABARIA_LIFETIME;
    scale.vx = scale.vy = scale.vz = ((growth + SCALE_BASE) * g_MabariaBaseScale) >> 12;
    if (effect->frame < FADE_START_FRAME) {
        fade = 0;
    } else {
        fade = (effect->frame - FADE_START_FRAME) * FADE_PER_FRAME;
    }
    fade += ((FP12_ONE - fade) * g_MabariaBaseFade) >> 12;
    RotMatrixYXZ(&effect->rot, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MabariaModelDesc.color = fade;
    g_MabariaBufferPtr = BattleModelAddPrims(&g_MabariaModelDesc, g_CurrentDb->ot, 12, g_MabariaBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame >= MABARIA_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    return;
}

static void MabariaAnimationUpdate(void) {
    MabariaData* effect;
    MabariaData* child;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused != 0) {
        return;
    }

    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MabariaRenderShell)];
        child->pos = effect->pos;
        child->rot = effect->rot;
    }

    if (effect->frame == 4) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MabariaRenderShell)];
        child->pos = effect->pos;
        child->rot = effect->rot;
    }

    if (effect->frame == 8) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MabariaRenderShell)];
        child->pos = effect->pos;
        child->rot = effect->rot;
    }

    if (effect->frame == 16) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }

    effect->frame++;
}

static void MabariaAttachToTarget(s32 target, s32 callbackArg) {
    MabariaData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(MabariaAnimationUpdate)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
    effect->pos.vx -= (rsin(g_BattleModels[target].rootRot.vy) * g_BattleModels[target].collisionRadius) >> 12;
    effect->pos.vz -= (rcos(g_BattleModels[target].rootRot.vy) * g_BattleModels[target].collisionRadius) >> 12;
    effect->rot = g_BattleModels[target].rootRot;
    effect->target = target;
}

static void MabariaDoubleBufferFlip(void) {
    MabariaData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_MabariaBufferPtr = g_MabariaPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void MabariaMainSetup(s32 targetMask, s32 callbackArg) {
    g_MabariaBaseScale = 0x2000;
    g_MabariaBaseFade = 0;
    BattleEffectRegister(MabariaDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 0, MabariaAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_MBARIA);
}

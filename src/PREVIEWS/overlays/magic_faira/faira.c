//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Fire2 (ファイラ / Fira), tier 2.

#define FADE_IN_FRAMES 8
#define FADE_OUT_START 16
#define LIFETIME 24

#define SCALE_MAX 0x7FFF

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 scale;
    char pad[0x12];
} HOST_SLOT FairaData;

u8 g_FairaPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_FairaBufferPtr;
extern FairaData g_BattleEffectSlots[];

MATRIX g_FairaMatrix;

static void FairaMainSetup(s32 targetMask, s32 callbackArg);

u32 g_FairaTexture[13328]; // from the disc
s32 g_FairaModel[245]; // from the disc
SVECTOR g_FairaRotation = {1024, 1024, 1024, 0};
u16 g_FairaUvOffsets[4] = {0, 127, 26624, 26751};

void* MAGIC_Faira(s32 targetMask, s32 callbackArg) {
    FairaMainSetup(targetMask, callbackArg);
    return NULL;
}

static void FairaRenderModel(void) {
    MATRIX composedMatrix;
    char pad[0x10];
    VECTOR scale;
    FairaData* effect;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    desc = (ModelRenderDesc*)getScratchAddr(0);
    RotMatrixYXZ(&g_FairaRotation, &g_FairaMatrix);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&g_FairaMatrix, &scale);
    g_FairaMatrix.t[0] = effect->pos.vx;
    g_FairaMatrix.t[1] = effect->pos.vy;
    g_FairaMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_FairaMatrix, &composedMatrix);
    SetRotMatrix(&composedMatrix);
    SetTransMatrix(&composedMatrix);

    desc->model = g_FairaModel;
    desc->flags = MODEL_SEMI_TRANS;
    desc->uvOffset = g_FairaUvOffsets[effect->frame & 3];
    if (effect->frame < FADE_IN_FRAMES) {
        desc->color = (effect->frame + 1) * 14;
    } else if (effect->frame < FADE_OUT_START) {
        desc->color = 0x80;
    } else if (effect->frame < LIFETIME) {
        desc->color = (0x80 - ((effect->frame - FADE_OUT_START + 1) * 14));
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }

    desc->tpage = ((effect->frame >> 3) & 1) | 0x20;
    desc->clut = 0;
    g_FairaBufferPtr = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_FairaBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
    }
    return;
}

static void FairaAttachToTarget(s32 target, s32 callbackArg) {
    FairaData* effect;
    s32 scale;

    effect = &g_BattleEffectSlots[BattleEffectRegister(FairaRenderModel)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
    effect->pos.vy = 0;
    scale = BattleGetTargetRadius(target);
    if (scale > SCALE_MAX) {
        scale = SCALE_MAX;
    }
    effect->scale = scale;
    BattleQueueTargetImpact(target);
}

static void FairaDoubleBufferFlip(void) {
    FairaData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_FairaBufferPtr = &g_FairaPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void FairaMainSetup(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(g_FairaTexture, 0, 0, 0);
    BattleEffectRegister(FairaDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 0, FairaAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targetMask), SFX_FIRA);
}

//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Reflect (リフレク / Reflect).

// Three rings spawn 8 frames apart, each growing a little faster than the
// last; Scale starts at RING_START_SCALE and gains ScaleStep every frame.
#define RING_LIFETIME 16
#define RING_START_SCALE 0x200

// Fade is the GTE depth cue toward SetFarColor, black here, so a ring
// dissolves into the background as it approaches 0x1000.
#define FADE_START_FRAME 8
#define FADE_PER_FRAME 0x200

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot;
    s16 scale;
    s16 scaleStep;
    s16 target;
    char pad[6];
} HOST_SLOT RefrecData;

s32 g_RefrecBaseScale;
s32 g_RefrecBaseFade;
u8 g_RefrecPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_RefrecBufferPtr;
extern RefrecData g_BattleEffectSlots[];

static void RefrecMainSetup(s32 targetMask, s32 callbackArg);

u8 g_RefrecRingModel[1660]; // from the disc
ModelRenderDesc g_RefrecRingDesc = {(s32*)g_RefrecRingModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 32, 0};

void* MAGIC_Refrec(s32 targetMask, s32 callbackArg) {
    RefrecMainSetup(targetMask, callbackArg);
    return NULL;
}

static void RefrecRenderRing(void) {
    VECTOR scale;
    MATRIX matrix;
    RefrecData* effect;
    s32 growth;
    s32 fade;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    growth = (effect->scale * g_RefrecBaseScale) >> 12;
    scale.vx = scale.vy = scale.vz = growth;
    if (effect->frame < FADE_START_FRAME) {
        fade = 0;
    } else {
        fade = (effect->frame - FADE_START_FRAME) * FADE_PER_FRAME;
    }
    fade += ((FP12_ONE - fade) * g_RefrecBaseFade) >> 12;
    RotMatrixYXZ(&effect->rot, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_RefrecRingDesc.color = fade;
    g_RefrecBufferPtr = BattleModelAddPrims(&g_RefrecRingDesc, g_CurrentDb->ot, 12, g_RefrecBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame >= RING_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->scale += effect->scaleStep;
        }
    }
    return;
}

static void RefrecAnimationUpdate(void) {
    RefrecData* child;
    RefrecData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(RefrecRenderRing)];
            child->pos = effect->pos;
            child->rot = effect->rot;
            child->scale = RING_START_SCALE;
            child->scaleStep = 0x160;
        }
        if (effect->frame == 8) {
            child = &g_BattleEffectSlots[BattleEffectRegister(RefrecRenderRing)];
            child->pos = effect->pos;
            child->rot = effect->rot;
            child->scale = RING_START_SCALE;
            child->scaleStep = 0x180;
        }
        if (effect->frame == 16) {
            child = &g_BattleEffectSlots[BattleEffectRegister(RefrecRenderRing)];
            child->pos = effect->pos;
            child->rot = effect->rot;
            child->scale = RING_START_SCALE;
            child->scaleStep = 0x1A0;
        }
        if (effect->frame == 24) {
            BattleQueueTargetImpact(effect->target);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

static void RefrecAttachToTarget(s32 target, s32 callbackArg) {
    BattleModel* model;
    RefrecData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(RefrecAnimationUpdate)];
    model = &g_BattleModels[target];
    BattleGetPartPosition(target, model->boneIndices[0], &effect->pos);
    effect->pos.vx -= (rsin(model->rootRot.vy) * model->collisionRadius) >> 12;
    effect->pos.vz -= (rcos(model->rootRot.vy) * model->collisionRadius) >> 12;
    effect->rot = model->rootRot;
    effect->target = target;
}

static void RefrecDoubleBufferFlip(void) {
    RefrecData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_RefrecBufferPtr = g_RefrecPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void RefrecMainSetup(s32 targetMask, s32 callbackArg) {
    g_RefrecBaseScale = 0x2000;
    g_RefrecBaseFade = 0;
    BattleEffectRegister(RefrecDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 0, RefrecAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_REFLECT);
}

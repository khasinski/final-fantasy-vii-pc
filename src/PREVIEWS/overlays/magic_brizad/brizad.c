//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Ice (ブリザド / Blizzard), tier 1.

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 pad0;
    SVECTOR rot;
    SVECTOR pos;
    s16 scale;
    char pad1[6];
} HOST_SLOT BrizadData;

// The fade is the GTE depth-cue factor, driving vertex colour toward
// SetFarColor -- black here. Primitives are semi-transparent and blended
// additively, so the model fades to invisible rather than to a dark shape.
#define BRIZAD_LIFETIME 15
#define GROWTH_PER_FRAME (3 * 4096 / (BRIZAD_LIFETIME - 1))
#define FADE_PER_FRAME (4096 / (BRIZAD_LIFETIME - 1))

// ScaleMatrix writes into MATRIX.m, which is s16, so the scale clamps here.
#define SCALE_MAX 0x7FFF

extern BrizadData g_BattleEffectSlots[];
u8 g_BrizadPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_BrizadBufferPtr;

u8 g_BrizadIceModel[3092]; // from the disc
ModelRenderDesc g_BrizadIceDesc = {(s32*)g_BrizadIceModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 32, 0};

static void BrizadRenderIce(void) {
    MATRIX matrix;
    VECTOR scaleVec;
    BrizadData* effect;
    s16 frame;
    s16 fade;
    s32 growth;
    s32 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    growth = (effect->scale * GROWTH_PER_FRAME);
    scale = (effect->frame * growth) >> 12;
    if (scale > SCALE_MAX) {
        scale = SCALE_MAX;
    }
    scaleVec.vx = scaleVec.vy = scaleVec.vz = scale;
    frame = effect->frame;
    if (frame < 0) {
        fade = 0;
    } else {
        fade = frame * FADE_PER_FRAME;
    }
    RotMatrixYXZ(&effect->rot, &matrix);
    ScaleMatrix(&matrix, &scaleVec);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_BrizadIceDesc.color = fade;
    g_BrizadBufferPtr = BattleModelAddPrims(&g_BrizadIceDesc, g_CurrentDb->ot, 12, g_BrizadBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame >= BRIZAD_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void BrizadSpawnIce(void) {
    BrizadData* child;
    BrizadData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizadRenderIce)];
            BattleGetPartPosition(effect->target, g_BattleModels[effect->target].boneIndices[0], &child->pos);
            child->rot.vx = child->rot.vy = child->rot.vz = 0;
            child->scale = BattleGetTargetRadius(effect->target);
            BattleQueueTargetImpact(effect->target);
            if (effect->frame == 0) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

// Same as BrizadAttachToTarget; never registered.
static void BrizadAttachToTargetUnused(s32 target, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(BrizadSpawnIce)].target = target;
}

static void BrizadAttachToTarget(s32 target, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(BrizadSpawnIce)].target = target;
}

static void BrizadDoubleBufferFlip(void) {
    BrizadData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_BrizadBufferPtr = g_BrizadPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

void* MAGIC_Brizad(s32 targetMask, s32 callbackArg) {
    BattleEffectRegister(BrizadDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 4, BrizadAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), SFX_BLIZZARD);
    return NULL;
}

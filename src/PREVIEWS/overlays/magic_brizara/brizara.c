//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Ice2 (ブリザラ / Blizzara), tier 2: three spinning ice models shrink onto the
// target, then three more grow out of it.

typedef struct {
    s16 startFrame; // growing ice: extra frames to hold at full size
    s16 frame;
    s16 target;
    s16 pad0;
    SVECTOR rot;
    SVECTOR pos;
    char pad1[8];
} HOST_SLOT BrizaraData;

extern BrizaraData g_BattleEffectSlots[];

u8 g_BrizaraPrimBuffer[2][MAGIC_PAGE_SIZE];
void* g_BrizaraBufferPtr;

// 4bpp TIM + four 16-colour CLUTs, uploaded on setup
u32 g_BrizaraTexture[8693]; // from the disc
ModelRenderDesc g_BrizaraSpinningIceDesc = {&g_BrizaraTexture[8232], MODEL_SEMI_TRANS, 0, 128, 32, 0};
ModelRenderDesc g_BrizaraGrowingIceDesc = {&g_BrizaraTexture[8232], MODEL_SEMI_TRANS, 0, 128, 32, 0};

static void BrizaraRenderSpinningIce(void) {
    MATRIX* matrix;
    VECTOR* scale;
    BrizaraData* effect;
    s32 frame;

    matrix = (MATRIX*)getScratchAddr(4);
    scale = (VECTOR*)getScratchAddr(0);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale->vx = scale->vy = scale->vz = (-(effect->frame * 0xC00) / 15) + 0xC00;
    frame = effect->frame;
    if (frame < 5) {
        g_BrizaraSpinningIceDesc.color = (frame << 7) / 5;
    } else {
        frame -= 5;
        if (frame < 10) {
            g_BrizaraSpinningIceDesc.color = 0x80;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    RotMatrixYXZ(&effect->rot, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BrizaraBufferPtr = BattleModelAddPrims(&g_BrizaraSpinningIceDesc, g_CurrentDb->ot, 12, g_BrizaraBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        effect->rot.vx += 0x100;
        effect->rot.vy += 0x80;
        effect->rot.vz += 0x40;
    }
}

static void BrizaraRenderGrowingIce(void) {
    MATRIX* matrix;
    VECTOR* scale;
    BrizaraData* effect;
    s16 hold;
    s32 frame;
    s32 fadeFrame;
    s32 holdFrame;

    matrix = (MATRIX*)getScratchAddr(4);
    scale = (VECTOR*)getScratchAddr(0);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    frame = effect->frame;
    if (frame < 5) {
        g_BrizaraGrowingIceDesc.color = 0x80;
        scale->vx = scale->vy = scale->vz = (frame << 11) / 5;
    } else {
        hold = effect->startFrame;
        frame -= 5;
        if (frame < (hold + 5)) {
            g_BrizaraGrowingIceDesc.color = 0x80;
            scale->vx = scale->vy = scale->vz = 0x800;
        } else {
            holdFrame = frame - 5;
            fadeFrame = holdFrame - hold;
            if (fadeFrame < 5) {
                scale->vx = scale->vy = scale->vz = 0x800;
                g_BrizaraGrowingIceDesc.color = (-(fadeFrame << 7) / 5) + 0x80;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    RotMatrixYXZ(&effect->rot, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BrizaraBufferPtr = BattleModelAddPrims(&g_BrizaraGrowingIceDesc, g_CurrentDb->ot, 12, g_BrizaraBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
    }
}

static void BrizaraSpawnIce(void) {
    BrizaraData* child;
    BrizaraData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderSpinningIce)];
            child->pos = effect->pos;
            child->rot.vx = child->rot.vy = child->rot.vz = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderSpinningIce)];
            child->pos = effect->pos;
            child->rot.vx = child->rot.vy = 0x200;
            child->rot.vz = -0x200;
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderSpinningIce)];
            child->pos = effect->pos;
            child->rot.vy = -0x200;
            child->rot.vx = -0x200;
            child->rot.vz = 0x200;
        }
        if (effect->frame == 15) {
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderGrowingIce)];
            child->startFrame = 4;
            child->pos = effect->pos;
            child->rot.vx = child->rot.vy = child->rot.vz = 0;
        }
        if (effect->frame == 17) {
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderGrowingIce)];
            child->startFrame = 2;
            child->pos = effect->pos;
            child->rot.vx = child->rot.vy = 0x200;
            child->rot.vz = -0x200;
        }
        if (effect->frame == 19) {
            child = &g_BattleEffectSlots[BattleEffectRegister(BrizaraRenderGrowingIce)];
            child->startFrame = 0;
            child->pos = effect->pos;
            child->rot.vx = child->rot.vy = -0x200;
            child->rot.vz = 0x200;
        }
        if (effect->frame == 25) {
            BattleQueueTargetImpact(effect->target);
            if (effect->frame == 25) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

static void BrizaraAttachToTarget(s32 target, s32 callbackArg) {
    BrizaraData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(BrizaraSpawnIce)];
    effect->target = target;
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
}

static void BrizaraDoubleBufferFlip(void) {
    BrizaraData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_BrizaraBufferPtr = g_BrizaraPrimBuffer[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

void* MAGIC_Brizara(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(g_BrizaraTexture, 0, 0, 0);
    BattleEffectRegister(BrizaraDoubleBufferFlip);
    MagicAnimationRegister(targetMask, callbackArg, 0, BrizaraAttachToTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), SFX_BLIZZARA);
    return NULL;
}

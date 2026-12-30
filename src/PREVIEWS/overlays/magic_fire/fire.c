//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"
#include <libc.h>

// Fire (ファイア / Fire), tier 1.

#define FIRE_PAGE_SIZE 0x4000

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 boneIndex;
    SVECTOR pos;
    s16 pad0;
    s16 depthBias;
    char pad1[0xC];
} HOST_SLOT FireData;

extern FireData g_BattleEffectSlots[];
u8 g_FirePrimBuffer[2][FIRE_PAGE_SIZE];
void* g_FireBufferPtr;

// 4bpp TIM + four 16-colour CLUTs, uploaded on setup
u32 g_FireTexture[16424]; // from the disc
u32 g_FireSpriteFrames[111]; // from the disc
SpriteRenderDesc g_FireSpriteDesc = {(SpriteAnim*)g_FireSpriteFrames, {128, 128, 128, 44}, 0, 0};

static void FireRenderSprite(void) {
    FireData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    BattleSetBillboardMatrix(&effect->pos, 0x1000, effect->depthBias);
    g_FireSpriteDesc.frameIndex = effect->frame;
    g_FireBufferPtr = BattleSpriteAnimAdd(&g_FireSpriteDesc, g_CurrentDb->ot, 12, g_FireBufferPtr);
    if (g_BattlePaused == 0) {
        effect->frame++;
        if (effect->frame >= 14) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void FireAnimationUpdate(void) {
    char unused[0x10];
    FireData* child;
    FireData* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            BattleQueueTargetImpact(effect->target);
        }
        if (!(effect->frame & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(FireRenderSprite)];
            effect->boneIndex = (effect->boneIndex + (rand() & 0xF) + 1) % g_BattleModels[effect->target].numBones;
            BattleGetPartPosition(effect->target, effect->boneIndex, &child->pos);
            child->depthBias = effect->depthBias;
        }
        effect->frame++;
        if (effect->frame >= 5) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void FireAttachToTarget(s32 target, s32 callbackArg) {
    FireData* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(FireAnimationUpdate)];
    effect->target = target;
    effect->boneIndex = 0;
    effect->depthBias = -g_BattleModels[target].collisionRadius;
}

static void FireDoubleBufferFlip(void) {
    FireData* effect;
    u8* buf;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    buf = g_FirePrimBuffer[1];
    if (g_DbIndex != 0) {
        buf = g_FirePrimBuffer[0];
    }
    g_FireBufferPtr = buf;

    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

void* MAGIC_Fire(s32 targetMask, s32 callbackArg) {
    BattleSetLoadTimToVram(g_FireTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, callbackArg, 0, FireAttachToTarget);
    BattleEffectRegister(FireDoubleBufferFlip);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), SFX_FIRE);
    return NULL;
}

void FireUnused(void) { SysNop(); }

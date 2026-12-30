//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"

// Lv5 Death (レベル5デス / Level 5 Death).

#define LV5DETH_PAGE_SIZE 0xC000

#define TARGET_LIFETIME 45
#define FADE_IN_FRAMES 8
#define FADE_OUT_START_FRAME 37
#define RESULT_POPUP_FRAME 35

#define FAR_DEPTH_PER_FRAME 320
#define FAR_DEPTH_MAX 2560
#define SCREEN_FADE_LIFETIME 53

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    u16 scale;
    union {
        s16 target;            // ring / sprite / attach effects
        s16 fadeOutStartFrame; // screen-fade effect only
    } u;
    char pad[0x10];
} HOST_SLOT Lv5DeathData;

extern Lv5DeathData g_BattleEffectSlots[];

// Flat 16-point ring of radius 976 lying in the XY plane at z = -21.

static void Lv5DeathMainSetup(s32 targetMask, s32 callbackArg);

// 8bpp TIM + 256-colour CLUT, uploaded on setup
u32 g_Lv5dethTexture[16546]; // from the disc
s32 g_Lv5dethRingModel[375]; // from the disc
SpriteRenderDesc g_Lv5dethSpriteDesc = {(SpriteAnim*)&g_Lv5dethTexture[16456], {128, 128, 128, 46}, 0, 0};
u8 g_Lv5dethPrimBuffer[2][LV5DETH_PAGE_SIZE];
void* g_Lv5dethBufferPtr;
Lv5DeathData* g_Lv5dethFlipEffect; // slot running Lv5DeathDoubleBufferFlip
s32 g_Lv5dethTargetsRemaining;

static void Lv5DeathDoubleBufferFlip(void) {
    u8* buf;

    buf = g_Lv5dethPrimBuffer[1];
    if (g_DbIndex == 0) {
        buf = g_Lv5dethPrimBuffer[0];
    }
    g_Lv5dethBufferPtr = buf;
    if (g_BattleEffectCount < 2) {
        *(s32*)g_Lv5dethFlipEffect = EFFECT_DONE;
    }
}

void* MAGIC_Lv5Death(s32 targetMask, s32 callbackArg) {
    Lv5DeathMainSetup(targetMask, callbackArg);
    return NULL;
}

static void Lv5DeathRenderRing(void) {
    // Not used: BattleSetBillboardMatrix does the work for which other effects keep these three.
    SVECTOR unusedRotation;
    MATRIX unusedMatrix;
    VECTOR unusedScale; // see above
    Lv5DeathData* effect;
    s32 scale;
    s32 frame;
    ModelRenderDesc* desc;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scale = effect->scale << 16;
    BattleSetBillboardMatrix(&effect->pos, scale >> 16, -(scale >> 19));

    desc = (ModelRenderDesc*)getScratchAddr(0);
    desc->model = g_Lv5dethRingModel;
    desc->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    desc->color = 0x800;
    desc->tpage = 0;
    desc->clut = 0;

    frame = effect->frame;
    if (frame < FADE_IN_FRAMES) {
        frame <<= 8;
        desc->color = 0x1000 - frame;
    } else if (frame >= FADE_OUT_START_FRAME) {
        desc->color = (frame << 8) - 0x1D00;
    }

    SetFarColor(0, 0, 0);
    g_Lv5dethBufferPtr = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_Lv5dethBufferPtr);

    if (effect->frame >= TARGET_LIFETIME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (g_BattlePaused == 0) {
        effect->frame++;
    }
    return;
}

static void Lv5DeathRenderTargetSprite(void) {
    Lv5DeathData* effect;
    s32 frame;
    u8 intensity;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    g_Lv5dethSpriteDesc.frameIndex = effect->frame & 7;

    frame = effect->frame;
    if (frame < FADE_IN_FRAMES) {
        intensity = frame * 16;
    } else if (frame >= FADE_OUT_START_FRAME) {
        intensity = -128 - ((frame - FADE_OUT_START_FRAME) * 16);
    } else {
        intensity = 128;
    }
    g_Lv5dethSpriteDesc.color.r = g_Lv5dethSpriteDesc.color.g = g_Lv5dethSpriteDesc.color.b = intensity;

    scale = effect->scale;
    BattleSetBillboardMatrix(&effect->pos, scale, -(scale >> 2));
    g_Lv5dethBufferPtr = BattleSpriteAnimAdd(&g_Lv5dethSpriteDesc, g_CurrentDb->ot, 12, g_Lv5dethBufferPtr);

    if (effect->frame >= TARGET_LIFETIME) {
        effect->startFrame = EFFECT_DONE;
        g_Lv5dethTargetsRemaining--;
    }
    if (g_BattlePaused == 0) {
        if (effect->frame == RESULT_POPUP_FRAME) {
            BattleQueueTargetImpact(effect->u.target);
        }
        effect->frame++;
    }
}

static void Lv5DeathScreenFade(void) {
    Lv5DeathData* effect;
    s32 farDepth;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->frame < FADE_IN_FRAMES) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        farDepth = effect->frame * FAR_DEPTH_PER_FRAME;
    } else if (g_Lv5dethTargetsRemaining <= 0) {
        if (effect->u.fadeOutStartFrame == 0) {
            effect->u.fadeOutStartFrame = effect->frame;
        }
        farDepth = FAR_DEPTH_MAX - (effect->frame - effect->u.fadeOutStartFrame) * FAR_DEPTH_PER_FRAME;
    } else {
        farDepth = FAR_DEPTH_MAX;
    }

    if (effect->frame >= SCREEN_FADE_LIFETIME) {
        farDepth = 0;
        effect->startFrame = EFFECT_DONE;
    }

    g_BattleStageTint.level = farDepth;
    if (g_BattlePaused == 0) {
        effect->frame++;
    }
}

static void Lv5DeathAttachToTarget(s32 target, s32 callbackArg) {
    Lv5DeathData* effect;
    Lv5DeathData* ring;

    effect = &g_BattleEffectSlots[BattleEffectRegister(Lv5DeathRenderTargetSprite)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[0], &effect->pos);
    effect->scale = 0x1CCC;
    effect->u.target = target;

    ring = &g_BattleEffectSlots[BattleEffectRegister(Lv5DeathRenderRing)];
    ring->pos = effect->pos;
    ring->scale = 0x13DC;

    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_LV5DETH);
}

static void Lv5DeathMainSetup(s32 targetMask, s32 callbackArg) {
    Lv5DeathData* effect;
    s32 count;
    s32 i;

    g_Lv5dethFlipEffect = &g_BattleEffectSlots[BattleEffectRegister(Lv5DeathDoubleBufferFlip)];
    BattleSetLoadTimToVram(g_Lv5dethTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(Lv5DeathScreenFade)];
    effect->u.fadeOutStartFrame = 0;
    MagicAnimationRegister(targetMask, callbackArg, 2, Lv5DeathAttachToTarget);

    i = 0;
    count = 0;
    while (i < NUM_BATTLE_ACTOR) {
        if ((targetMask >> i++) & 1) {
            count++;
        }
    }
    g_Lv5dethTargetsRemaining = count;
}

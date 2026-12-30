//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rotation; // of the flash: the way to push it. The light itself takes a place from here, see below
    s16 pad14[3];
    s16 target;
    s16 pad1C[2];
} HOST_SLOT MagicLightEffect;

extern MagicLightEffect g_BattleEffectSlots[];
s16 g_MagicSavedModelFlags[NUM_BATTLE_ACTOR];
extern u32 g_MagicImpactTexture[];

#define DARKEN_FRAME 2
#define FADE_IN_FRAME 4
#define FADE_OUT_FRAME 20
#define HIT_FRAME 30
#define LIGHT_FRAMES 40

#ifndef LIGHT_FADE_IN
#define LIGHT_FADE_IN BattleScreenFlashIn
#define LIGHT_FADE_OUT BattleScreenFlashOut
void LIGHT_FADE_IN(s32 frames);
void LIGHT_FADE_OUT(s32 frames);
#else
void LIGHT_FADE_IN(s16 frames);
void LIGHT_FADE_OUT(s16 frames);
#endif

// A flash at the caster, two frames of a black stage without units. Then light covers the screen, and as it goes out,
// the target is hit. The flash is pushed towards the place in .rotation, but the original never sets that: it is what
// the last user of the slot left there.
void MagicUpdateLight(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    MagicLightEffect* child;
    SVECTOR offset;
    MATRIX facing;
    s32 flag;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
            child->rotation.vx = 0;
            child->rotation.vy = ratan2(effect->rotation.vx - effect->pos.vx, effect->rotation.vz - effect->pos.vz);
            offset.vx = offset.vy = 0;
            offset.vz = 100;
            RotMatrixYXZ(&child->rotation, &facing);
            facing.t[0] = facing.t[1] = facing.t[2] = 0;
            SetRotMatrix(&facing);
            SetTransMatrix(&facing);
            RotTransSV(&offset, &offset, &flag);
            child->pos.vx = effect->pos.vx + offset.vx;
            child->pos.vy = effect->pos.vy + offset.vy;
            child->pos.vz = effect->pos.vz + offset.vz;
        }
        if (effect->frame == DARKEN_FRAME) {
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
            g_BattleStageTint.level = 0x1000;
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_MagicSavedModelFlags[i] = g_BattleModels[i].specialFlags;
                g_BattleModels[i].specialFlags |= BATTLE_MODEL_INACTIVE;
            }
        }
        if (effect->frame == FADE_IN_FRAME) {
            g_BattleStageTint.level = 0;
            LIGHT_FADE_IN(15);
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleModels[i].specialFlags = g_MagicSavedModelFlags[i];
            }
        }
        if (effect->frame == FADE_OUT_FRAME) {
            LIGHT_FADE_OUT(15);
        }
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->target);
            BattlePlaySoundAtActor(0x95, effect->target, AKAO_PAN_CENTER);
        }
        if (effect->frame > HIT_FRAME && effect->frame < HIT_FRAME + 5) {
            for (i = 0; i < 2; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
                BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
                child->pos.vx += rand() % 1000 - 500;
                child->pos.vy += rand() % 1000 - 500;
                child->pos.vz += rand() % 1000 - 500;
            }
        }
        if (++effect->frame == LIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Starts the attack on one target.
void MagicAttachLight(s32 target, s32 caster) {
    MagicLightEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLight)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    effect->target = target;
}

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicImpactTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, caster, 4, MagicAttachLight);
    BattlePlaySoundAtActor(0x6B, caster, AKAO_PAN_CENTER);
}

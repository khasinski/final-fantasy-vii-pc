//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "attack_target.h"

// The flames of heatbu; magikal.c makes the coloured balls of magikal out of the same code.
#ifndef BREATH_SOUND
#define BREATH_SOUND 0x165
#define BREATH_RED 32             // the glow of the stage; without it the stage darkens
#define FADE_LEVEL 0xA00          // of the stage
#define BREATH_END_SOUND SFX_NULL // silence
#endif

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 growth;
    s16 pad18[4];
} HOST_SLOT MagicPuffEffect;

// Where the puffs go: a box around the targets.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // half of the width
    s16 width;
    s16 floor; // how far the bottom of the box is below pos
    s16 height;
    s16 scale; // of the puffs
    s16 pad16[5];
} HOST_SLOT MagicBreathEffect;

#define PUFFS_PER_FRAME 1
#define FLIGHT_FRAMES 17 // to the place in the box
#define RISE_START 7
#define RISE_FRAMES 9 // to the height of the place, then the speed halves after every frame
#define GROW_FRAMES 11
#define PUFF_FADE 10  // the last frame in full brightness
#define FADE_FRAMES 8 // of the stage
#define IMPACT_FRAME 45
#define BRIGHTEN_FRAME 47
#define BREATH_FRAMES 55

extern MagicPuffEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicPuff;
s32 g_MagicTargets;
SVECTOR g_MagicMouth;

// Flies to its place in the box. On the way it starts to rise, over the height of the place, slows down and fades.
void MagicDrawPuff(void) {
    MagicPuffEffect* effect = CURRENT_EFFECT;
    u8 level;

    if (effect->frame >= PUFF_FADE) {
        level = 0x80 - (effect->frame - PUFF_FADE) * 16;
    } else {
        level = 0x80;
    }
    g_MagicPuff.color.r = g_MagicPuff.color.g = g_MagicPuff.color.b = level;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame > FLIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vz += effect->velocity.vz;
        }
        if (effect->frame >= RISE_START) {
            effect->pos.vy += effect->velocity.vy;
            if (effect->frame >= RISE_START + RISE_FRAMES) {
                effect->velocity.vy >>= 1;
            }
        }
        if (effect->frame < GROW_FRAMES) {
            effect->scale += effect->growth;
        }
        effect->frame++;
    }
}

// Breathes puffs into the box while the stage changes its colour.
void MagicUpdateBreath(void) {
    MagicBreathEffect* effect;
    MagicPuffEffect* puff;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    s32 i;
    s16 level;

    if (g_BattlePaused) {
        return;
    }
    effect = (MagicBreathEffect*)CURRENT_EFFECT;
    if (effect->frame >= 2 && effect->frame < 33) {
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            puff->pos = g_MagicMouth;
            x = effect->pos.vx + rand() % effect->width - effect->radius;
            y = effect->pos.vy - rand() % effect->height + effect->floor;
            z = effect->pos.vz + rand() % effect->width - effect->radius;
            puff->velocity.vx = (x - g_MagicMouth.vx) / FLIGHT_FRAMES;
            puff->velocity.vy = (y - g_MagicMouth.vy) / RISE_FRAMES;
            puff->velocity.vz = (z - g_MagicMouth.vz) / FLIGHT_FRAMES;
            if (puff->velocity.vy > 0) { // never down, also to a place below the mouth
                puff->velocity.vy = -puff->velocity.vy;
            }
            puff->scale = 0;
            random = rand() % 4096 + 2048;
            puff->growth = ((effect->scale * random) >> 12) / GROW_FRAMES;
        }
    }
    if (effect->frame < FADE_FRAMES) {
#ifdef BREATH_RED
        g_BattleStageTint.color.r = BREATH_RED;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
#else
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
#endif
        level = effect->frame * (FADE_LEVEL / FADE_FRAMES);
    } else if (effect->frame >= BRIGHTEN_FRAME) {
        level = FADE_LEVEL - (effect->frame - BRIGHTEN_FRAME) * (FADE_LEVEL / FADE_FRAMES);
        if (level < 0) {
            level = 0;
        }
    } else {
        level = FADE_LEVEL;
    }
    if (effect->frame == IMPACT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= BREATH_FRAMES) {
        level = 0;
#ifdef BREATH_END_SOUND
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), BREATH_END_SOUND);
        g_BattleStageTint.color.r = 0;
#endif
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicBreathEffect* effect = (MagicBreathEffect*)CURRENT_EFFECT;
    s32 half;

    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_MOUTH], &g_MagicMouth);
    effect = (MagicBreathEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBreath)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -1536;
    effect->radius = 2048;
    effect->width = 4096;
    effect->scale = 2621;
    half = -(effect->pos.vy >> 1);
    effect->floor = half;
    effect->height = half * 3;
    effect->floor <<= 1;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), BREATH_SOUND);
}

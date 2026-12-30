//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"

// A ball of fire flickers over the targets, then three rings of fire spread out one inside the other. Flames burn all
// around meanwhile.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 phase;
    s16 spin;   // of a ring. Of the ball: how far it is pulled towards the camera
    s16 size;   // of the tasks that start the rings and the flames: the radius of the target
    s16 growth; // of a ring. Of the ball: how fast it shrinks, of the flames: how much larger the new ones are
    s16 step;   // of the flames' growth. Of the ball: its full size
    s16 pad18[4];
} HOST_SLOT MagicFireEffect;

#define BALL_FRAMES 12
#define FLAME_FRAMES 7
#define FLAMES_START 3
#define FLAMES_END 37
#define FLAMES_FRAMES 46
#define RINGS_FRAME 8
#define RING_APPEAR_FRAMES 13
#define DARK_FRAMES 8
#define DARK_LEVEL 0xE00
#define HIT_FRAME 29
#define BRIGHTEN_FRAME 38
#define FIRE_FRAMES 46
#define GROUP_RADIUS 0x600

extern MagicFireEffect g_BattleEffectSlots[];
extern s32 g_MagicInnerModel[];
extern s32 g_MagicOuterSphereModel[];
extern SpriteRenderDesc g_MagicBall;
extern SpriteRenderDesc g_MagicFlame;
s32 g_MagicTargets;

// Turns and widens. The inner ring has a model of its own, and each has its own time.
#define DRAW_RING(function, ringModel, fadeFrame, fadeStep, frames)                                                    \
    void function(void) {                                                                                              \
        MagicFireEffect* effect = CURRENT_EFFECT;                                                                      \
        SVECTOR rotation;                                                                                              \
        MATRIX matrix;                                                                                                 \
        VECTOR scale;                                                                                                  \
        ModelRenderDesc* model;                                                                                        \
        s16 level;                                                                                                     \
                                                                                                                       \
        rotation.vx = 0;                                                                                               \
        rotation.vy = effect->angle + effect->phase;                                                                   \
        rotation.vz = 0;                                                                                               \
        PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);                                               \
        level = 0x80;                                                                                                  \
        model = SCRATCH_MODEL;                                                                                         \
        SET_MODEL_DESC(model, ringModel, MODEL_SEMI_TRANS, level, BLEND_ADD, 0);                                       \
        if (effect->frame < RING_APPEAR_FRAMES) {                                                                      \
            SCRATCH_MODEL->color = level - (RING_APPEAR_FRAMES - effect->frame) * 9;                                   \
        } else if (effect->frame >= fadeFrame) {                                                                       \
            SCRATCH_MODEL->color = level - (effect->frame - fadeFrame) * fadeStep;                                     \
        }                                                                                                              \
        g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                              \
        if (effect->frame >= frames) {                                                                                 \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
        if (!g_BattlePaused) {                                                                                         \
            effect->size += effect->growth;                                                                            \
            if (effect->size < 0) {                                                                                    \
                effect->size = 0x7000;                                                                                 \
            }                                                                                                          \
            effect->angle += effect->spin;                                                                             \
            effect->frame++;                                                                                           \
        }                                                                                                              \
    }

DRAW_RING(MagicDrawInnerRing, g_MagicInnerModel, 20, 14, 29)
DRAW_RING(MagicDrawMiddleRing, g_MagicOuterSphereModel, 22, 9, 35)
DRAW_RING(MagicDrawOuterRing, g_MagicOuterSphereModel, 23, 9, 36)

void MagicUpdateFire(void) {
    MagicFireEffect* effect;
    MagicFireEffect* child;
    s16 level;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == RINGS_FRAME) {
        size = effect->size << 12;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawInnerRing)];
        child->angle = 0;
        child->phase = 0;
        child->spin = -20;
        child->pos = effect->pos;
        child->size = (size / 750) >> 1;
        child->growth = size / 24000;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMiddleRing)];
        child->angle = 0;
        child->phase = -0x400;
        child->spin = -34;
        child->pos = effect->pos;
        child->size = (size / 620) >> 1;
        child->growth = size / 19840;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOuterRing)];
        child->angle = 0;
        child->phase = -0x400;
        child->spin = -26;
        child->pos = effect->pos;
        child->size = (size / 600) >> 1;
        child->growth = size / 19200;
    }
    if (effect->frame < DARK_FRAMES) {
        g_BattleStageTint.color.r = 0x20;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * (DARK_LEVEL / DARK_FRAMES);
    } else if (effect->frame >= BRIGHTEN_FRAME) {
        level = DARK_LEVEL - (effect->frame - BRIGHTEN_FRAME) * 597;
        if (level < 0) {
            level = 0;
        }
    } else {
        level = DARK_LEVEL;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= FIRE_FRAMES) {
        level = 0;
        g_BattleStageTint.color.r = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicDrawBall(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -effect->spin);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BALL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        switch (effect->frame) {
        case 2:
        case 6:
            BattleScreenFlashIn(1);
            effect->size -= effect->growth;
            break;
        case 3:
            BattleScreenFlashOut(2);
            effect->size -= effect->growth;
            break;
        case 4:
            effect->size = effect->step;
            break;
        case 7:
            BattleScreenFlashOut(4);
            effect->size -= effect->growth;
            break;
        case 0:
        case 1:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
            effect->size -= effect->growth;
            break;
        }
        effect->frame++;
    }
}

void MagicDrawFlame(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;

    g_MagicFlame.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FLAME_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateFlames(void) {
    MagicFireEffect* effect = CURRENT_EFFECT;
    MagicFireEffect* child;
    s32 size;
    s32 radius;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= FLAMES_START && effect->frame < FLAMES_END) {
        radius = effect->size;
        scale = (radius << 12) / 650;
        radius += radius >> 1;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlame)];
            child->pos = effect->pos;
            child->pos.vx += rand() % (radius * 2) - radius;
            child->pos.vy += rand() % (radius * 2) - radius;
            child->pos.vz += rand() % (radius * 2) - radius;
            size = effect->growth + 0x800 + rand() % 0x1000;
            child->size = (size * scale) >> 12;
        }
        effect->growth += effect->step;
    }
    if (effect->frame >= FLAMES_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicFireEffect* effect;
    MagicFireEffect* child;
    MagicFireEffect* slots;
    s32 radius;
    s32 target;
    s32 count;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicDrawBall)];
    if (count == 1) {
        BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
        radius = g_BattleModels[target].collisionRadius + 0x100;
        if (radius > MAX_UNIT_RADIUS) {
            radius = MAX_UNIT_RADIUS;
        }
    } else {
        BattleEntityGetCenter(g_MagicTargets, &effect->pos);
        effect->pos.vy = -0x500;
        radius = GROUP_RADIUS;
    }
    effect->size = 0x5555;
    effect->growth = 0xAAA;
    effect->spin = radius >> 1;
    effect->step = effect->size;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFire)];
    child->pos = effect->pos;
    child->size = radius;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFlames)];
    child->pos = effect->pos;
    child->size = radius;
    child->growth = 0;
    child->step = 0x80;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_FIRAGA);
}

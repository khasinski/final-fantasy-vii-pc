//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "attack_target.h"

// The card's trick: diamonds spray out above the target and bounce over the ground among sparkles.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // .pad pulls it down
    s16 angleX;
    s16 spinX;
    s16 angleZ;
    s16 spinZ;
    s16 size; // of sparkles and bursts: the first of them to draw; of the trick: how far around the target they appear
    s16 pad1E;
} HOST_SLOT MagicGemEffect;

#define SPARKLE_COUNT 200
#define SPARKLES 4 // that one task draws
#define BURSTS 2
#define GEM_FRAMES 30
#define GEM_FADE_FRAME 24
#define HIT_FRAME 35
#define TRICK_FRAMES 40

extern MagicGemEffect g_BattleEffectSlots[];
extern s32 g_MagicCoinModel[];
extern SpriteRenderDesc g_MagicSparkle;
SpriteRenderDesc g_MagicBurst;
s32 g_MagicNextSparkle;
SVECTOR g_MagicSparkles[SPARKLE_COUNT]; // .pad is the size

#define DRAW_SPARKLES(sprite, count)                                                                                   \
    sprite.frameIndex = effect->frame;                                                                                 \
    sparkle = effect->size;                                                                                            \
    for (i = 0; i < (count); i++) {                                                                                    \
        BattleSetBillboardMatrix(                                                                                      \
            &g_MagicSparkles[sparkle], g_MagicSparkles[sparkle].pad, -(g_MagicSparkles[sparkle].pad >> 3));            \
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                            \
        if (++sparkle >= SPARKLE_COUNT) {                                                                              \
            sparkle = 0;                                                                                               \
        }                                                                                                              \
    }

void MagicDrawSparkles(void) {
    MagicGemEffect* effect = CURRENT_EFFECT;
    s32 sparkle;
    s32 i;

    DRAW_SPARKLES(g_MagicSparkle, SPARKLES);
    if (effect->frame >= 2) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawBursts(void) {
    MagicGemEffect* effect = CURRENT_EFFECT;
    s32 sparkle;
    s32 i;

    DRAW_SPARKLES(g_MagicBurst, BURSTS);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawCoin(void) {
    MagicGemEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = effect->angleX;
    rotation.vy = 0;
    rotation.vz = effect->angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicCoinModel, 0, 0x80, BLEND_ADD, 0);
    if (effect->frame >= GEM_FADE_FRAME) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color = 0x80 - (effect->frame - GEM_FADE_FRAME) * 21;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= GEM_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy < 0) {
            effect->pos.vy += effect->velocity.vy;
            effect->velocity.vy += effect->velocity.pad;
            effect->velocity.pad -= effect->velocity.pad >> 4;
        } else {
            effect->velocity.vx = effect->velocity.vx / 3 * 2;
            effect->velocity.vz = effect->velocity.vz / 3 * 2;
            effect->velocity.vy = -((effect->velocity.vy >> 2) + rand() % 45);
            effect->velocity.pad = (effect->velocity.pad >> 3) + rand() % 25;
            effect->pos.vy += effect->velocity.vy;
        }
        effect->angleX += effect->spinX;
        effect->angleZ += effect->spinZ;
        effect->frame++;
    }
}

void MagicUpdateTrick(void) {
    MagicGemEffect* effect;
    MagicGemEffect* child;
    VECTOR direction;
    s32 value; // which way and how fast a gem turns, then the next sparkle
    s32 range; // the speed of a gem, then half the width
    s32 spin;
    s32 size;
    s32 height;
    s32 width;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= 4 && effect->frame < 11) {
        for (i = 0; i < 6; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCoin)];
            child->pos = effect->pos;
            direction.vx = rand() % 4096 - 0x800;
            direction.vy = 0;
            direction.vz = rand() % 4096 - 0x800;
            VectorNormal(&direction, &direction);
            range = rand() % 80 + 60;
            child->velocity.vx = (range * direction.vx) >> 12;
            child->velocity.vy = -(rand() % 60 + 165);
            child->velocity.vz = (range * direction.vz) >> 12;
            child->velocity.pad = rand() % 22 + 26;
            value = rand() % 6 - 3;
            if (value == 0) {
                value = 3;
            }
            spin = (rand() % 72 + 84) * value;
            child->spinX = spin;
            child->angleX = spin * 2;
            spin = (rand() % 67 + 46) * value;
            child->angleZ = child->spinZ = spin;
            child->size = 0x492;
        }
    }
    if (effect->frame >= 1 && effect->frame < 14) {
        value = g_MagicNextSparkle;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBursts)];
        child->size = value;
        range = 0x100;
        width = 0x200;
        size = 0x1400;
        for (i = 0; i < BURSTS; i++) {
            g_MagicSparkles[value].vx = effect->pos.vx + (rand() % width - range);
            g_MagicSparkles[value].vy = effect->pos.vy + (rand() % width - range);
            g_MagicSparkles[value].vz = effect->pos.vz + (rand() % width - range);
            g_MagicSparkles[value].pad = (size * (rand() % 4096 + 0xA00)) >> 12;
            if (++value >= SPARKLE_COUNT) {
                value = 0;
            }
        }
        g_MagicNextSparkle = value;
    }
    if (effect->frame >= 8 && effect->frame < 20) {
        value = g_MagicNextSparkle;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkles)];
        child->size = value;
        range = effect->size;
        width = range * 2;
        size = 0x1400;
        height = -effect->pos.vy;
        for (i = 0; i < SPARKLES; i++) {
            g_MagicSparkles[value].vx = effect->pos.vx + (rand() % width - range);
            g_MagicSparkles[value].vy = effect->pos.vy + rand() % height;
            g_MagicSparkles[value].vz = effect->pos.vz + (rand() % width - range);
            g_MagicSparkles[value].pad = (size * (rand() % 3584 + 0x800)) >> 12;
            if (++value >= SPARKLE_COUNT) {
                value = 0;
            }
        }
        g_MagicNextSparkle = value;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicFirstTarget);
    }
    if (effect->frame >= TRICK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicCardResolve(s32 target, s32 caster) {
    MagicGemEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTrick)];
    SVECTOR head;
    s32 radius;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[PART_HEAD], &head);
    effect->pos.vy = head.vy - 0x200;
    radius = g_BattleModels[target].collisionRadius + 0x300;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
    g_MagicNextSparkle = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1DB);
}

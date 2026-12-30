//! PSYQ=3.3 CC1=2.6.3
#include "triangle.h"
#include "hit_draw.h"

#ifdef RETAIL_JP
#define INNER_RING_SCALE 0x3000
#define OUTER_RING_SCALE 0x5000
#define RING_COLOR_STEP 4
#else
#define INNER_RING_SCALE 0x1800
#define OUTER_RING_SCALE 0x2800
#define RING_COLOR_STEP 6
#endif

extern s16 g_MagicRingLevel;
VECTOR g_MagicRingScale;
extern ModelRenderDesc g_MagicRing;
extern s32* g_MagicRingModels[4];
extern SpriteRenderDesc g_MagicFlash;
extern s16 g_MagicBoltDirections[12];

// Two columns of lightning, one inside the other, that stand on the ground and turn against each other. The level rises
// in eight frames and falls in seven, so it ends at 1 instead of 0.
void MagicDrawRings(void) {
    MATRIX matrix;
    SVECTOR angles;
    MagicTriangleEffect* effect = CURRENT_EFFECT;

    angles.vy = effect->frame << 6;
    angles.vx = angles.vz = 0;
    RotMatrix(&angles, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vz = INNER_RING_SCALE;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicRing.color = g_MagicRingLevel * RING_COLOR_STEP;
    g_MagicRing.model = g_MagicRingModels[effect->frame % 4];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    angles.vy = -effect->frame << 6;
    angles.vx = angles.vz = 0;
    RotMatrix(&angles, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vz = OUTER_RING_SCALE;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = 0;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
#ifndef RETAIL_JP
    g_MagicRing.model = g_MagicRingModels[(effect->frame + 2) % 4];
#endif
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 8) {
            g_MagicRingLevel++;
        }
        if (effect->frame >= 13) {
            g_MagicRingLevel--;
        }
        effect->frame++;
        if (effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The flash in the middle of the rings; it throws a bolt in each of its first twelve frames.
void MagicDrawFlash(void) {
    MagicTriangleEffect* bolt;
    MagicTriangleEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, (s16)(rsin(effect->frame * 102) * 4), 0);
    g_MagicFlash.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 12) {
            bolt = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBolt)];
            bolt->pos.vx = effect->pos.vx;
            bolt->pos.vy = effect->pos.vy;
            bolt->pos.vz = effect->pos.vz;
            bolt->velocity.vx = bolt->velocity.vy = 0;
            bolt->velocity.vz = g_MagicBoltDirections[effect->frame] * 340 + rand() % 200 - 100;
            bolt->type = rand() % 2;
        }
        effect->frame++;
        if (effect->frame == FLASH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The triangle, then rings and flash at the target, and at last webs of light and sparks with a pulse.
void MagicUpdatePath(void) {
    MATRIX rotation;  // unused, like the two below: for children that fly off in all directions
    SVECTOR angles;   // the original reserves this space
    SVECTOR velocity; // the original reserves this space
    MagicTriangleEffect* effect = CURRENT_EFFECT;
    MagicTriangleEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTriangle)];
        child->pos.vx = 0;
        child->pos.vy = -600;
        child->pos.vz = -1700;
        child->velocity.vx = (effect->velocity.vx - child->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (-2000 - child->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (effect->velocity.vz - child->pos.vz) / FLIGHT_FRAMES;
        child->angle = 0;
        child->scale = 0x6000;
#ifndef RETAIL_JP
        g_BattleStageTint.color.r = 0x20;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 8;
        BattleStartStageFade(0x1000, 20);
#endif
    }
    if (effect->frame == 38) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRings)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
#ifdef RETAIL_JP
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0x20;
        BattleStartStageFade(0x1000, 10);
#endif
    }
    if (effect->frame == 60) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
    }
    if (effect->frame == 63) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x95, effect->target, 0);
    }
    if (effect->frame >= 59 && effect->frame < 63) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        child->pos.vx += rand() % 600 - 300;
        child->pos.vy += rand() % 600 - 300;
        child->pos.vz += rand() % 600 - 300;
        child->type = rand() % 4;
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            child->pos.vx += rand() % 1600 - 800;
            child->pos.vy += rand() % 1600 - 800;
            child->pos.vz += rand() % 1600 - 800;
            child->type = BURST_SPARKS;
        }
    }
    effect->frame++;
    if (effect->frame == UPDATE_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#ifdef RETAIL_JP
#define BURST_DEPTH(effect) 0
#else
#define BURST_DEPTH(effect) (effect)->depth
#endif

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[4];
    s16 depth;
    s16 kind;
    s16 scale;
    s16 pad1A;
    s16 target;
    s16 caster; // set, but nothing reads it
} HOST_SLOT MagicBurstEffect;

#define BURST_SPAWN_FRAMES 22
#define IMPACT_FRAME 30
#define MAX_BURST_RADIUS 2730 // the scale is up to 12 times as much and must fit into a s16

extern MagicBurstEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicBurst;
SpriteAnim* g_MagicBurstFrames[2];

void MagicDrawBurst(void) {
    MagicBurstEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, BURST_DEPTH(effect));
    g_MagicBurst.frames = g_MagicBurstFrames[effect->kind];
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicBurstFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A burst a frame, on random parts of the target.
void MagicUpdateBursts(void) {
    MagicBurstEffect* effect = CURRENT_EFFECT;
    MagicBurstEffect* burst;
#ifndef RETAIL_JP
    s16 radius;
#endif

    g_BattlePrim = BattleAddScreenFlash(0, 0, (s16)(effect->frame % 2 * 32 + 32));
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < BURST_SPAWN_FRAMES) {
        burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        BattleGetPartPosition(effect->target, rand() % g_BattleModels[effect->target].numBones, &burst->pos);
#ifdef RETAIL_JP
        burst->pos.vx += rand() % 400 - 200;
        burst->pos.vy += rand() % 400 - 200;
        burst->pos.vz += rand() % 400 - 200;
        burst->scale = rand() % 4096 + 0x1800;
#else
        burst->depth = -g_BattleModels[effect->target].collisionRadius;
        radius = g_BattleModels[effect->target].collisionRadius;
        if (radius > MAX_BURST_RADIUS) {
            radius = MAX_BURST_RADIUS;
        }
        burst->scale = radius * 6 + rand() % (radius * 6);
#endif
        burst->kind = rand() % 2;
    }
    if (++effect->frame == IMPACT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnBursts(s32 target, s32 caster) {
    MagicBurstEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBursts)];

    effect->target = target;
    effect->caster = caster;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnBursts);
    BattlePlaySoundAtActor(0x186, caster, 0);
}

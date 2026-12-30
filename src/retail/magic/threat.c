//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"

// Threat: a row of puffs, each of which bursts where it appears, runs from the mouth of the caster to the target.

#define FLIGHT_FRAMES 16

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 target;
    s16 pad18[4];
} HOST_SLOT MagicThreatEffect;

extern MagicThreatEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSprite;
s32 g_MagicSpriteFrames; // the count at the head of the sprite's data

void MagicDrawSprite(void) {
    MagicThreatEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicSprite.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicSpriteFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateThreat(void) {
    MagicThreatEffect* child;
    MagicThreatEffect* effect;

    effect = CURRENT_EFFECT;
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSprite)];
        child->pos = effect->pos;
        child->scale = 0x2000;
        effect->frame++;
        if (effect->frame >= FLIGHT_FRAMES) {
            BattleSpawnKeyframeEffectOnUnit(effect->target, 50);
            BattleQueueTargetImpact(effect->target);
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    SVECTOR dest;
    MagicThreatEffect* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateThreat)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &dest);
    effect->velocity.vx = (dest.vx - effect->pos.vx) / FLIGHT_FRAMES;
    effect->velocity.vy = (dest.vy - effect->pos.vy) / FLIGHT_FRAMES;
    effect->velocity.vz = (dest.vz - effect->pos.vz) / FLIGHT_FRAMES;
    effect->target = target;
}

//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 index; // of the picture in the shot, for its size
    s16 pad16;
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicShotEffect;

#define FLIGHT_FRAMES 12

extern MagicShotEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicShot;
extern s16 g_MagicShotScales[];
extern u32 g_MagicShotTexture[];
extern u32 g_MagicImpactTexture[];

// One picture of a shot on its way to the target
void MagicDrawShot(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, g_MagicShotScales[effect->index], 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == FLIGHT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Six pictures, each of its own size, make the shot; explosions cover the target when it arrives.
void MagicUpdateShots(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MagicShotEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 3) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShot)];
            child->pos.vx = effect->pos.vx - i * (effect->velocity.vx / 2);
            child->pos.vy = effect->pos.vy - i * (effect->velocity.vy / 2);
            child->pos.vz = effect->pos.vz - i * (effect->velocity.vz / 2);
            child->velocity.vx = effect->velocity.vx;
            child->velocity.vy = effect->velocity.vy;
            child->velocity.vz = effect->velocity.vz;
            child->index = i + effect->frame * 2;
        }
    }
    if (effect->frame == FLIGHT_FRAMES) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 11 && effect->frame < 20) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
        // Original bug: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += -400 + rand() % 800;
        child->pos.vy += -400 + rand() % 800;
        child->pos.vz += -400 + rand() % 800;
    }
    if (++effect->frame == 40) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The shot at one target, from the PART_MOUTH of the caster
void MagicSpawnShots(s32 target, s32 caster) {
    MagicShotEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShots)];
    SVECTOR to;

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &to);
    effect->velocity.vx = (to.vx - effect->pos.vx) / FLIGHT_FRAMES;
    effect->velocity.vy = (to.vy - effect->pos.vy) / FLIGHT_FRAMES;
    effect->velocity.vz = (to.vz - effect->pos.vz) / FLIGHT_FRAMES;
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicShotTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicImpactTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnShots);
    BattlePlaySoundAtActor(0x66, caster, AKAO_PAN_CENTER);
}

//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define WALK_STEPS 4 // only three of them are made

s16 g_MagicTargets; // never read, like the center
SVECTOR g_MagicCenter;

// The caster will walk three quarters of the way to the place in front of the first target, in three frames.
void MagicStart(s32 targets, s32 caster) {
    Bushin2Effect* effect;
    SVECTOR unused; // the original reserves this space
    s16 distance;
    s32 z;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBushin)];
    effect->pos.vx = MODEL_POS(caster)->vx;
    effect->pos.vy = MODEL_POS(caster)->vy;
    effect->pos.vz = MODEL_POS(caster)->vz;
    effect->vel.vx = MODEL_POS(g_BattleTargetSlots[0])->vx;
    effect->vel.vy = MODEL_POS(g_BattleTargetSlots[0])->vy;
    effect->vel.vz = MODEL_POS(g_BattleTargetSlots[0])->vz;
    distance = g_BattleModels[g_BattleTargetSlots[0]].collisionRadius + TARGET_DISTANCE;
    if (effect->vel.vz < effect->pos.vz) {
        z = effect->vel.vz + distance;
    } else {
        z = effect->vel.vz - distance;
    }
    effect->vel.vz = z;
    effect->vel.vx = (effect->vel.vx - effect->pos.vx) / WALK_STEPS;
    effect->vel.vz = (effect->vel.vz - effect->pos.vz) / WALK_STEPS;
    g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.b = 0;
    g_BattleStageTint.color.r = 0x60;
    BattleStartStageFade(0x1000, 10);
    g_BattleMenuLocked = 1;
    MagicInitDrops();
}

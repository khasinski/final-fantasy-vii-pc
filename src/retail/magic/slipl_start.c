//! PSYQ=3.3 CC1=2.6.3
#include "slipl.h"

void MagicSpawnStar(s32 target, s32 caster) {
    MagicSleepEffect* effect;
    MagicSleepEffect* sparks;
    SVECTOR unused; // the original reserves this space
    s32 value;

    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->spin = effect->angle = 0;
    effect->pos.vy -= effect->pos.vy >> 1;
    effect->radius = (u16)g_BattleModels[target].collisionRadius * 2;
    if (effect->radius > MAX_UNIT_RADIUS) {
        effect->radius = MAX_UNIT_RADIUS;
    }
    value = effect->radius / HIT_FRAME;
    effect->radiusStep = value > 0 ? value : 1;
    value = -(effect->pos.vy * 3 / STAR_LAST_FRAME);
    effect->rise = value < 22 ? 22 : value;
    value = 188;
    effect->size = 0x400;
    effect->growth = value;
    effect->target = target;
    sparks = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
    sparks->pos = effect->pos;
    sparks->radius = g_BattleModels[target].collisionRadius;
    sparks->radiusStep = sparks->radius * 2;
    sparks->rise = g_BattleModels[target].shadowScaleX + g_BattleModels[target].shadowScaleZ;
    sparks->rise = MAX(sparks->rise, 0x1000);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 1, MagicSpawnStar);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_SLEEPEL);
}

//! PSYQ=3.3 CC1=2.6.3

#include "fist.h"

#ifndef FIST_HIT_EFFECT
#define FIST_HIT_EFFECT 0x3A
#endif
#define FIST_LAUNCH_EFFECT 0x27
#define ATTACK_FRAMES 30

void MagicUpdateFists(void) {
    MagicFistEffect* effect = CURRENT_EFFECT;
    MagicFistEffect* fist;
    SVECTOR unused[5]; // the original reserves this space

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        fist = &g_BattleEffectSlots[BattleEffectRegister(MagicMoveFist)];
        BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[PART_HAND], &fist->pos);
        fist->velocity.vx = (effect->velocity.vx - fist->pos.vx) / g_MagicFlightTime;
        fist->velocity.vy = (effect->velocity.vy - fist->pos.vy) / g_MagicFlightTime;
        fist->velocity.vz = (effect->velocity.vz - fist->pos.vz) / g_MagicFlightTime;
        fist->hand = 0;
        BattleSpawnKeyframeEffectAt(&fist->pos, FIST_LAUNCH_EFFECT, 0);
        if (g_MagicBothFists == 1) {
            fist = &g_BattleEffectSlots[BattleEffectRegister(MagicMoveFist)];
            BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[PART_OTHER_HAND],
                                  &fist->pos);
            fist->velocity.vx = (effect->velocity.vx - fist->pos.vx) / g_MagicFlightTime;
            fist->velocity.vy = (effect->velocity.vy - fist->pos.vy) / g_MagicFlightTime;
            fist->velocity.vz = (effect->velocity.vz - fist->pos.vz) / g_MagicFlightTime;
            fist->hand = 1;
            BattleSpawnKeyframeEffectAt(&fist->pos, FIST_LAUNCH_EFFECT, 0);
        }
    }
    if (effect->frame == g_MagicFlightTime) {
        BattleEffectRegister(MagicFlashScreen);
        BattleSpawnKeyframeEffectOnUnitScaled(effect->target, FIST_HIT_EFFECT, 0x1000);
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x14, effect->target, 0);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

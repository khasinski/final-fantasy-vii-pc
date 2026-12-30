//! PSYQ=3.3 CC1=2.6.3

#include "shot.h"

s16 g_MagicShotCount;

// The star flies for twenty frames, then a disc of light widens on the target among a shower of sparks.
void MagicUpdateShot(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    MagicShotEffect* child;
    SVECTOR rotation; // unused, like the three below: left over, MagicUpdatePath in shot_update_triple.c has them
    SVECTOR offset;
    SVECTOR direction;
    MATRIX matrix;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShot)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / SHOT_FLIGHT;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / SHOT_FLIGHT;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / SHOT_FLIGHT;
    }
    if (effect->frame == SHOT_FLIGHT) {
        BattleQueueTargetImpact(effect->target);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        BattlePlaySoundAtActor(0x189, effect->target, AKAO_PAN_CENTER);
    }
    if (effect->frame >= 19 && effect->frame < 28) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 1600 - 800;
            child->pos.vy += rand() % 1600 - 800;
            child->pos.vz += rand() % 1600 - 800;
            child->picture = i;
        }
    }
    if (++effect->frame == 40) {
#ifndef RETAIL_JP
        if (--g_MagicShotCount == 0) {
            BattleStartStageFade(0, 10);
        }
#endif
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicShotEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShot)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
#ifndef RETAIL_JP
    g_MagicShotCount++;
#endif
}

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x188, caster, AKAO_PAN_CENTER);
#ifndef RETAIL_JP
    g_MagicShotCount = 0;
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0xC00, 10);
#endif
}

//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // of the attack: set to caster's place, unused; of an impact: its place
    SVECTOR targetPos;
    s16 pad14[4];
    s16 target;
    s16 caster;
} HOST_SLOT MagicAttackEffect;

#define FIRST_IMPACT 22
#define SECOND_IMPACT 55 // also the hit
#define SOUND_FRAME 30
#define ATTACK_FRAMES 70

extern MagicAttackEffect g_BattleEffectSlots[];

void MagicUpdateAttack(void) {
    MagicAttackEffect* effect = CURRENT_EFFECT;
    MagicAttackEffect* impact;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == FIRST_IMPACT || effect->frame == SECOND_IMPACT) {
        impact = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBattleImpact)];
        impact->pos.vx = effect->targetPos.vx;
        impact->pos.vy = effect->targetPos.vy;
        impact->pos.vz = effect->targetPos.vz;
        BattlePlaySoundAtActor(SFX_SHURIKEN_CRIT, effect->caster, 0);
    }
    if (effect->frame == SOUND_FRAME) {
        BattlePlaySoundAtActor(0x30, effect->caster, 0);
    }
    if (effect->frame == SECOND_IMPACT) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnAttack(s32 target, s32 caster) {
    MagicAttackEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->targetPos);
    effect->target = target;
    effect->caster = caster;
}

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnAttack);
}

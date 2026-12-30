//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[4];
    s16 target;
    s16 pad16[5];
} HOST_SLOT MagicBlastEffect;

extern MagicBlastEffect g_BattleEffectSlots[];

// Ten bursts around the attacker, who blows up.
void MagicUpdateBlast(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;
    MagicBlastEffect* burst;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < 10) {
        burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
        burst->pos.vx = effect->pos.vx + rand() % 1000 - 500;
        burst->pos.vy = effect->pos.vy + rand() % 1000 - 500;
        burst->pos.vz = effect->pos.vz + rand() % 1000 - 500;
    }
    if (effect->frame == 0) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == 20) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnBlast(s32 target, s32 caster) {
    MagicBlastEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBlast)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnBlast);
    BattlePlaySoundAtActor(SFX_EXPLOSION, caster, 0);
}

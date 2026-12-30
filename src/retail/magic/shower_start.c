//! PSYQ=3.3 CC1=2.6.3
#include "shower.h"
#include "hit_draw.h"

void MagicUpdateShower(void) {
    MagicShowerEffect* effect = CURRENT_EFFECT;
    MagicShowerEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in mizu.c turns its drops by them
    SVECTOR distance;
    MATRIX matrix;
    s16 angle;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateOrbs)];
        child->angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        distance.vx = effect->velocity.vx - child->pos.vx;
        distance.vz = effect->velocity.vz - child->pos.vz;
        child->scale = SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) / 24;
    }
    if (effect->frame == 32) {
        BattlePlaySoundAtActor(0x10B, effect->target, 0);
    }
    if (effect->frame == 48) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
    }
    if (effect->frame >= 41 && effect->frame < 48) {
        angle = effect->frame * 512 - 42 * 512;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += (rcos(angle) * 800) >> 12;
        child->pos.vy += (rsin(angle) * 800) >> 12;
        child->picture = 1;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += rand() % 600 - 300;
        child->pos.vy += rand() % 600 - 300;
        child->pos.vz += rand() % 600 - 300;
        child->picture = 0;
    }
    if (effect->frame == 90) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == 100) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicShowerEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShower)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    BattlePlaySoundAtActor(0x11F, caster, 0);
}

//! PSYQ=3.3 CC1=2.6.3
#include "toboe.h"

#ifdef RETAIL_JP
#define STAR_END 24
#else
#define STAR_END 25 // makes no difference: the attack ends after frame 23
#endif

void MagicUpdateWaves(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MagicWaveEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 10) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / RING_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / RING_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / RING_FRAMES;
        child->scale = 0x800;
    }
    if (effect->frame >= 16 && effect->frame < STAR_END) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
        child->velocity.vx = (rcos((effect->frame << 9) - 0x2400) * 60) >> 12;
        child->velocity.vy = (rsin((effect->frame << 9) - 0x2400) * 60) >> 12;
        child->pos.vx = effect->velocity.vx + child->velocity.vx * 10;
        child->pos.vy = effect->velocity.vy + child->velocity.vy * 10;
        child->pos.vz = effect->velocity.vz;
    }
    if (++effect->frame == 24) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnWaves(s32 target, s32 caster) {
    SVECTOR direction; // unused: left over, MagicAttachTarget in mgbeam_attach.c turns its beam to the target by it
    MagicWaveEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWaves)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnWaves);
    BattlePlaySoundAtActor(0x118, caster, AKAO_PAN_CENTER);
}

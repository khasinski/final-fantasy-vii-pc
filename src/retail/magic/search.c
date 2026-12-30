//! PSYQ=3.3 CC1=2.6.3
#include "search.h"

#define HIT_FRAME 16
#define HIT_SIGHT_TARGETS() BattleQueueTargetImpact(effect->target)
#include "sight_update.h"

void MagicSpawnSight(s32 target, s32 caster) {
    SVECTOR direction;
    MagicSightEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSight)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->targetPos);
    direction.vx = effect->targetPos.vx - effect->pos.vx;
    direction.vy = effect->targetPos.vy - effect->pos.vy;
    direction.vz = effect->targetPos.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBeamBasis);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnSight);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x400, 10);
    BattlePlaySoundAtActor(SFX_LASER, caster, AKAO_PAN_CENTER);
}

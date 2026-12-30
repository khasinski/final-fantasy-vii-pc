//! PSYQ=3.3 CC1=2.6.3
#include "scope.h"
#include "targets.h"

s16 g_MagicTargets; // not read

#define HIT_FRAME 32
#define HIT_SIGHT_TARGETS()                                                                                            \
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {                                                                           \
        if ((g_BattleCurrentTargetMask >> i) & 1) {                                                                    \
            BattleQueueTargetImpact(i);                                                                                \
        }                                                                                                              \
    }
#include "sight_update.h"

void MagicStart(s32 targets, s32 caster) {
    SVECTOR direction;
    MagicSightEffect* effect;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSight)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    MagicGetTargetCenter(targets, &effect->targetPos);
    direction.vx = effect->targetPos.vx - effect->pos.vx;
    direction.vy = effect->targetPos.vy - effect->pos.vy;
    direction.vz = effect->targetPos.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBeamBasis);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x400, 10);
    BattlePlaySoundAtActor(SFX_LASER, caster, AKAO_PAN_CENTER);
}

//! PSYQ=3.3 CC1=2.6.3
#include "sekika.h"
#include "beam_basis.h"

void MagicAttachTarget(s32 target, s32 caster) {
    SVECTOR direction;
    MagicStoneEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    direction.vx = effect->velocity.vx - effect->pos.vx;
    direction.vy = effect->velocity.vy - effect->pos.vy;
    direction.vz = effect->velocity.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBeamBasis);
    BattlePlaySoundAtActor(SFX_LASER, caster, 0);
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR unused; // the original reserves this space

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 10);
    BattlePlaySoundAtActor(SFX_LASER, caster, AKAO_PAN_CENTER);
    MagicInitShards();
}

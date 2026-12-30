//! PSYQ=3.3 CC1=2.6.3
#include "frog.h"

void MagicAttachTarget(s32 target, s32 caster) {
    SVECTOR direction;
    MagicFrogEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->height = g_BattleModels[target].collisionRadius + 200;
    effect->target = target;
    direction.vx = effect->velocity.vx - effect->pos.vx;
    direction.vy = effect->velocity.vy - effect->pos.vy;
    direction.vz = effect->velocity.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicHeading);
    BattlePlaySoundAtActor(SFX_LASER, caster, AKAO_PAN_CENTER);
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR unused; // the original reserves this space

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattleStartStageFade(0x1000, STAGE_FADE_FRAMES);
    g_BattleStageTint.color.r = 0x18;
    g_BattleStageTint.color.g = 0x10;
    g_BattleStageTint.color.b = 0;
}

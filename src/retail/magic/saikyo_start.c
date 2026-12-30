//! PSYQ=3.3 CC1=2.6.3
#include "saikyo.h"

s16 g_MagicTargets;

void MagicUpdateAttack(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MagicWaveEffect* child;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
        child->pos.vx = 0;
        child->pos.vy = -1200;
        child->pos.vz = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
        child->pos.vx = 0;
        child->pos.vy = -1200;
        child->pos.vz = 0;
        BattlePlaySoundAtActor(0x164, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame == 12) {
        BattleEffectRegister(MagicDrawFlare);
    }
    if (effect->frame == 28) {
        BattleStartStageFade(0, 16);
    }
    if (effect->frame == 40) {
        HIT_TARGETS();
    }
    if (++effect->frame == 50) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicWaveEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    // Nothing reads these two: the blast is always in the middle of the scene.
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 16);
}

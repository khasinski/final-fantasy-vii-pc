//! PSYQ=3.3 CC1=2.6.3

#include "wave.h"

extern MagicWaveEffect g_BattleEffectSlots[];

// The wave rolls from the caster to the targets.
void MagicStart(s32 targetMask, s32 caster) {
    MagicWaveEffect* effect;
    s16 i;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targetMask;
    for (i = 0; i < 4096; i++) {
        g_MagicSineTable[i] = rsin(i);
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWave)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->origin);
    BattleEntityGetCenter(targetMask, &effect->target);
    if (effect->origin.vz > effect->target.vz) {
        g_MagicWaveDirection *= -1;
    }
    BattlePlaySoundAtActor(0x132, caster, AKAO_PAN_CENTER);
    BattleEffectRegister(MagicFlipPage);
}

// Enemy attack 73, the second form of gesui: the wave comes from the side of the targets, towards the caster.
void MagicStartAlternate(s32 targetMask, s32 caster) {
    MagicWaveEffect* effect;
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targetMask;
    for (i = 0; i < 4096; i++) {
        g_MagicSineTable[i] = rsin(i);
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWave)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->origin);
    BattleEntityGetCenter(targetMask, &effect->target);
    if (effect->origin.vz < effect->target.vz) {
        g_MagicWaveDirection *= -1;
    }
    BattlePlaySoundAtActor(0x132, caster, AKAO_PAN_CENTER);
}

//! PSYQ=3.3 CC1=2.6.3

#include "eruption.h"
#include "launch.h"

#ifndef ERUPTION_SOUND
#define ERUPTION_SOUND 0x10B
#endif

// One eruption for each target, or with ERUPTION_ALL a single one for all of them.
void MagicStart(s32 targetMask, s32 caster) {
    s16 i;

#ifdef ERUPTION_ALL
    g_MagicTargets = targetMask;
#endif
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
#ifndef ERUPTION_ALL
    MagicAnimationRegister(targetMask, caster, 4, MagicAttachTarget);
#endif
    BattlePlaySoundAtActor(ERUPTION_SOUND, caster, AKAO_PAN_CENTER);
    for (i = 0; i < ERUPTION_PARTICLES; i++) {
        g_MagicParticles[i].active = 0;
    }
#ifdef ERUPTION_ALL
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &g_MagicPathStart);
    BattleEffectRegister(MagicUpdatePath);
#endif
}

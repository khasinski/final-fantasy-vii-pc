//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "launch.h"

#ifndef MAGIC_FRAME_STEP
#define MAGIC_FRAME_STEP 4 // frames from one target to the next
#endif

// Starts an attack on each target, one after the other or with a step of 0 all at once.
void MagicStart(s32 targetMask, s32 caster) {
#ifdef MAGIC_LOAD_FIRST
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
#else
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
#endif
    MagicAnimationRegister(targetMask, caster, MAGIC_FRAME_STEP, MagicAttachTarget);
}

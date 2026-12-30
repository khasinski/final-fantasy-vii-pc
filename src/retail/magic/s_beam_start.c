//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"

s32 g_MagicFrames; // set, never read

void MagicStart(s32 targets, s32 caster) {
    g_MagicTargetMask = targets;
    g_MagicFrames = (BattleCountSetBits(targets) - 1) * 5 + 23;
    BattleEntityGetCenter(targets, &g_MagicTargetCenter);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    BattleEffectRegister(MagicUpdateSBeam);
    g_MagicBeamPitch = g_BattleModels[caster].rootRot.vy + 0x400 < 0x800 ? -0x100 : 0x100;
}

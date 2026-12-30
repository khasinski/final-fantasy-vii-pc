//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

void MagicStart(s32 targets, s32 caster) {
    MagicQuakeEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateQuake)];
    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    g_AkaoCmd.opcode = AKAO_PLAY_TWO_SOUNDS;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = 0x173;
    g_AkaoCmd.params[2] = SFX_EXPLOSION;
    AkaoExec();
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 16);
}

//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

// White Wind, enemy skill 3: the rings come from the caster if they are one of the targets, else from the middle one.
void MagicStart(s32 targets, s32 caster) {
    MagicSparkleEffect* effect;
    s32 count;
    s32 center;
    s32 i;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    count = BattleCountSetBits(targets);
    g_MagicSparkleCount = count == 1 ? 6 : 3;
    g_MagicTargets = targets;
    if ((targets >> caster) & 1) {
        center = caster;
    } else {
        count = (count - 1) / 2;
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((targets >> i) & 1) {
                if (count == 0) {
                    center = i;
                    break;
                }
                count--;
            }
        }
    }
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];
    effect->target = center;
    BattleGetPartPosition(center, FIRST_BONE(center), &effect->pos);
    effect->pos.vy = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_HOWLING);
}

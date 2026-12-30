//! PSYQ=3.3 CC1=2.6.3
#include "fullcare.h"
#include "launch.h"

u16 g_MagicColors[COLORS];

// Every palette is the one before it, turned by one colour.
void MagicInitPalettes(void) {
    u16* colors = g_MagicColors;
    s32 i;
    s32 j;

    for (i = 0; i < COLORS; i++) {
        for (j = 0; j < COLORS; j++) {
            g_MagicPalettes[i][j] = colors[(j + i) & (COLORS - 1)];
        }
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicInitPalettes();
    BattleEffectRegister(MagicFlipPage);
    MagicClearParticles();
    BattleEffectRegister(MagicUpdateParticles);
    MagicAnimationRegister(targets, caster, 0, MagicAttachTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_FULLCARE);
}

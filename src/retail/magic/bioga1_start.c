//! PSYQ=3.3 CC1=2.6.3
#include "bioga1.h"

u16 g_MagicShades[SHADE_COUNT][16];
u16 g_MagicClut[16];

void MagicStart(s32 targets, s32 caster) {
    u16* clut;
    s32 shade;
    s32 i;

    BattleEffectRegister(MagicFlipPage);
    if (!g_BattleEffectOnlyAction) {
        clut = g_MagicClut;
        // The palette shifted by one more colour in every row. Nothing uses the result.
        for (shade = 0; shade < SHADE_COUNT; shade++) {
            g_MagicShades[shade][0] = 0;
            for (i = 1; i < 16; i++) {
                if (i - shade >= 2) {
                    g_MagicShades[shade][i] = clut[i - shade];
                } else {
                    g_MagicShades[shade][i] = clut[1];
                }
            }
        }
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    MagicAnimationRegister(targets, caster, 0, MagicSpawnPoison);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_BIOGA);
}

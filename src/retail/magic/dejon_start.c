//! PSYQ=3.3 CC1=2.6.3
#include "dejon.h"

#define PALETTE_OFFSET 11 // the first colour in the TIM of the texture, in halfwords
#define COLOR_COUNT 15    // without the transparent one

// Makes fifteen copies of the palette of the texture, each turned by one more colour.
void MagicStart(s32 targets, s32 caster) {
    u16* source;
    s32 color;
    s32 i;
    s32 j;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargetMask = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    source = (u16*)g_MagicTexture + PALETTE_OFFSET;
    for (i = 0; i < COLOR_COUNT; i++) {
        color = *source++;
        g_MagicPalettes[i][0] = 0;
        for (j = 0; j < COLOR_COUNT; j++) {
            g_MagicPalettes[j][(j + i) % COLOR_COUNT + 1] = color;
        }
    }
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicUpdateAttack);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x4F);
}

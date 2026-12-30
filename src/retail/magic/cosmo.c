//! PSYQ=3.3 CC1=2.6.3
#include "cosmo.h"

extern s16 g_MagicFlashRed;
extern s16 g_MagicFlashGreen;
extern s16 g_MagicFlashBlue;

// A flash over the whole screen. Green and blue go first, so it turns red.
void MagicDrawFlash(void) {
    MagicCosmoEffect* effect = CURRENT_EFFECT;

    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashRed, g_MagicFlashGreen, g_MagicFlashBlue);
    if (!g_BattlePaused) {
        if (effect->frame < 24) {
            g_MagicFlashGreen -= 10;
            g_MagicFlashBlue -= 10;
        }
        g_MagicFlashRed -= 4;
        if (++effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

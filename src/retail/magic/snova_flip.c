//! PSYQ=3.6 CC1=2.7.2 O=2
#include "flip.h"

// Super Nova uses two pointers prepared by MagicStart instead of a fixed array of primitive pages.
extern u8* g_SuperNovaPages[2];

void MagicFlipPage(void) {
    MagicPageEffect* effect = CURRENT_EFFECT;
    g_MagicPrimBuffer = g_SuperNovaPages[effect->page];

    effect->page ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

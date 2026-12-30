//! PSYQ=3.3 CC1=2.6.3

#include "flip.h"

extern void* g_MagicPageTable[2];

// As flip.c, but the addresses of the pages come from a table.
void MagicFlipPage(void) {
    MagicPageEffect* effect = CURRENT_EFFECT;

    g_MagicPrimBuffer = g_MagicPageTable[effect->page];
    effect->page ^= 1;
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

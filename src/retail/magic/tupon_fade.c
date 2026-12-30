//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponFadeEffect g_BattleEffectSlots[];

// Covers the screen with white; "step" changes the level until it is full or gone.
void MagicDrawWhiteFade(void) {
    TuponFadeEffect* effect = CURRENT_EFFECT;
    s32 level;
    u8 c;

    if (!g_BattlePaused) {
        if (effect->step != 0) {
            level = effect->level + effect->step;
            effect->level = level;
            if (level <= 0) {
                effect->startFrame = EFFECT_DONE;
                g_MagicFadeSlot = NULL;
                return;
            }
            if (level > 0xFFFF) {
                effect->level = 0xFFFF;
                effect->step = 0;
            }
        }
    }
    c = (effect->level & 0xFF00) >> 8;
    g_MagicFadeTiles[g_MagicFadeFlip].r0 = g_MagicFadeTiles[g_MagicFadeFlip].g0 = g_MagicFadeTiles[g_MagicFadeFlip].b0 =
        c;
    AddPrim(&g_CurrentDb->otFront[2], &g_MagicFadeTiles[g_MagicFadeFlip]);
    g_MagicFadeFlip ^= 1;
}

// Turns the screen white in "frames" frames.
void MagicStartWhiteFade(s32 frames) {
    TuponFadeEffect* effect;
    s32 step;

    if (g_MagicFadeSlot == NULL) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWhiteFade)];
        step = 0x10000 / frames;
        g_MagicFadeSlot = effect;
        effect->level = 0;
        effect->step = step;
    }
}

// Brings the picture back in "frames" frames.
void MagicFadeOutWhite(s32 frames) {
    if (g_MagicFadeSlot != NULL) {
        g_MagicFadeSlot->step = -g_MagicFadeSlot->level / frames;
    }
}

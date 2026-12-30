//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#ifndef FADE_COLOR
#define FADE_COLOR 0, 0, g_MagicFadeLevel
#define FADE_STAGE // the stage goes black along with the flash
#endif

extern EffectSlot g_BattleEffectSlots[];
extern s16 g_MagicFadeLevel;
extern s16 g_MagicFadeStep;

// Runs from MagicFadeIn until MagicFadeOut has brought the level back to zero. Nothing stops it at 255, and it only
// meets zero if the number of frames divides 255. light.c takes 15 and calls MagicFadeOut 16 frames after MagicFadeIn.
void MagicDrawFade(void) {
    EffectSlot* effect = CURRENT_EFFECT;

    g_BattlePrim = BattleAddScreenFlash(FADE_COLOR);
    if (!g_BattlePaused) {
        g_MagicFadeLevel += g_MagicFadeStep;
        if (g_MagicFadeLevel == 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicFadeIn(s16 frames) {
    g_MagicFadeLevel = 0;
    g_MagicFadeStep = 255 / frames;
    BattleEffectRegister(MagicDrawFade);
#ifdef FADE_STAGE
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(4096, 15);
#endif
}

void MagicFadeOut(s16 frames) {
    g_MagicFadeLevel = 255;
    g_MagicFadeStep = -(255 / frames);
#ifdef FADE_STAGE
    BattleStartStageFade(0, 15);
#endif
}

//! PSYQ=3.6 CC1=2.6.3
#include "effect.h"

#define RAMP_FRAMES 20

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad[9];
    s16 duration;
    s16 pad18[4];
} HOST_SLOT SuperNovaFlash;

extern SuperNovaFlash g_BattleEffectSlots[];
extern s16 g_SuperNovaWhitePhase;
extern s16 g_SuperNovaPulsePhase;

// Start at full white. Draw before stepping, even while the clock is stopped.
void MagicFadeFromWhite(void) {
    SuperNovaFlash* effect = CURRENT_EFFECT;
    s16 level = (rsin(g_SuperNovaWhitePhase * 51) * 255) >> 12;

    g_BattlePrim = BattleAddScreenFlash(level, level, level);
    if (!g_BattlePaused) {
        if (effect->frame >= effect->duration - RAMP_FRAMES) {
            g_SuperNovaWhitePhase--;
        }
        if (++effect->frame == effect->duration) {
            g_SuperNovaWhitePhase = RAMP_FRAMES;
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicPulseWhite(void) {
    SuperNovaFlash* effect = CURRENT_EFFECT;
    s16 level = (rsin(g_SuperNovaPulsePhase * 51) * 255) >> 12;

    g_BattlePrim = BattleAddScreenFlash(level, level, level);
    if (!g_BattlePaused) {
        if (effect->frame < RAMP_FRAMES) {
            g_SuperNovaPulsePhase++;
        }
        if (effect->frame >= effect->duration - RAMP_FRAMES) {
            g_SuperNovaPulsePhase--;
        }
        if (++effect->frame == effect->duration) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

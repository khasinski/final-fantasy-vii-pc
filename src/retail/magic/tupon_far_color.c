//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern EffectSlot g_BattleEffectSlots[];

#define FAR_COLOR_COUNT 6
#define FAR_COLOR_FRAMES 16

// Blends the stage's far colour through a cycle of six colours, 16 frames each.
void MagicCycleFarColor(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s16 frame;
    s32 t;
    s16 from;
    s32 to;

    if (!g_BattlePaused) {
        frame = effect->frame;
        t = ((frame % FAR_COLOR_FRAMES) << 12) / FAR_COLOR_FRAMES;
        from = frame / FAR_COLOR_FRAMES;
        from %= FAR_COLOR_COUNT;
        to = (from + 1) % FAR_COLOR_COUNT;
        g_BattleStageTint.color.r =
            g_MagicFarColors[from].r + (((g_MagicFarColors[to].r - g_MagicFarColors[from].r) * t) >> 12);
        g_BattleStageTint.color.g =
            g_MagicFarColors[from].g + (((g_MagicFarColors[to].g - g_MagicFarColors[from].g) * t) >> 12);
        g_BattleStageTint.color.b =
            g_MagicFarColors[from].b + (((g_MagicFarColors[to].b - g_MagicFarColors[from].b) * t) >> 12);
        effect->frame++;
        if (effect->frame >= 405) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

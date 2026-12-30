//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

extern CVECTOR g_MagicStageFarColor;

#define FADE_FRAMES 7
#define FADE_STEP 0x180

// Nothing starts it. It keeps setting the engine's counter to the same number.
void MagicSetTriangleCount(void) {
    EffectSlot* slot;

    g_BattleTrianglesTested = 0x140;
    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        slot->frame++;
    }
}

// Darkens the stage towards g_MagicStageFarColor, which is black.
void MagicFadeStageOut(void) {
    EffectSlot* slot;
    s32 fade;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == 0) {
            g_BattleStageTint.color = g_MagicStageFarColor;
        }
        fade = slot->frame * FADE_STEP;
        g_BattleStageTint.level = fade;
        g_BattleTrianglesDrawn = fade; // the counter takes the level
        if (slot->frame >= FADE_FRAMES) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// Brings the stage back. The world matrices of the effect are updated here, too.
// Original bug: every level is a step too high. The stage first gets darker than MagicFadeStageOut left it, and the
// last step stays.
void MagicFadeStageIn(void) {
    EffectSlot* slot;

    CompMatrix(&g_BattleWorldView.m, &g_MagicStageMat, &g_MagicWorldMat);
    CompMatrix(&g_MagicWorldMat, &g_MagicCauldronMat, &g_MagicCauldronWorldMat);
    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        g_BattleStageTint.level = (FADE_FRAMES + 1) * FADE_STEP - slot->frame * FADE_STEP;
        if (slot->frame >= FADE_FRAMES) {
            g_BattleStageTint.color.b = 0;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.r = 0;
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

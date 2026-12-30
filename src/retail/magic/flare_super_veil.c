//! PSYQ=3.3 CC1=2.6.3
#include "flare_super.h"

#define FADE_OUT 85
#define FADE_FRAMES 8

MagicSavedLook g_MagicSavedColors[NUM_BATTLE_ACTOR];

// Turns the stage and the fighters black for the time of the effect. While the flare runs, the veil hides the stage:
// it goes from black to g_MagicVeil.color, which is white, and back.
void MagicUpdateVeil(void) {
    MagicFlareEffect* effect;
    CVECTOR color;
    s32 alpha;
    s32 i;
    s32 frame;
    s16 level;

    if (g_MagicVeil.color.cd) {
        SetFarColor(g_MagicVeil.color.r, g_MagicVeil.color.g, g_MagicVeil.color.b);
        color.r = color.g = color.b = 0;
        DpqColor(&color, g_MagicVeil.level, &color);
        g_MagicVeil.color.cd = 1;
        MagicDrawVeil(color.r, color.g, color.b);
        g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
    } else {
        g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
    }
    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_MagicSavedColors[i].blendAlpha = g_BattleModels[i].blendAlpha;
            g_MagicSavedColors[i].pulsePhase = g_BattleModels[i].pulsePhase;
            g_MagicSavedColors[i].colorR = g_BattleModels[i].colorR;
            g_MagicSavedColors[i].colorG = g_BattleModels[i].colorG;
            g_MagicSavedColors[i].colorB = g_BattleModels[i].colorB;
            g_BattleModels[i].specialFlags |= BATTLE_MODEL_NO_CURSOR;
            g_BattleModels[i].blendAlpha = 0;
            g_BattleModels[i].colorR = g_BattleModels[i].colorG = g_BattleModels[i].colorB = 0;
        }
    }
    frame = effect->frame;
    if (frame < FADE_FRAMES) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            alpha = frame << 9;
            g_BattleModels[i].blendAlpha = alpha;
        }
    } else if (frame >= FADE_OUT) {
        alpha = 0x1000 - ((frame - FADE_OUT) << 9);
        if (alpha < 0) {
            alpha = 0;
        }
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleModels[i].blendAlpha = alpha;
        }
    }
    frame = effect->frame;
    if (frame < FADE_FRAMES) {
        level = frame << 9;
        if (level > 0x1000) {
            level = 0x1000;
        }
    } else if (frame >= FADE_OUT) {
        level = 0x1000 - ((frame - FADE_OUT) << 9);
        if (level < 0) {
            level = 0;
        }
    } else {
        level = 0x1000;
    }
    if (effect->frame == FADE_FRAMES) {
        BattleEffectRegister(MagicBeginSuperFlare);
    }
    if (effect->frame >= FADE_OUT + FADE_FRAMES) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_NO_CURSOR;
            g_BattleModels[i].blendAlpha = g_MagicSavedColors[i].blendAlpha;
            g_BattleModels[i].pulsePhase = g_MagicSavedColors[i].pulsePhase;
            g_BattleModels[i].colorR = g_MagicSavedColors[i].colorR;
            g_BattleModels[i].colorG = g_MagicSavedColors[i].colorG;
            g_BattleModels[i].colorB = g_MagicSavedColors[i].colorB;
        }
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

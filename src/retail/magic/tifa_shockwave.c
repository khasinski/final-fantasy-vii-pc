//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

extern s32 g_MagicShockwaveModel[];

// A ring of light that faces the camera, grows more and more slowly and fades.
void MagicTifaFlashRing(void) {
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;
    MATRIX* m;
    s32 fade;
    ColorWord outer;
    ColorWord fadedOuter;
    ColorWord inner;
    ColorWord fadedInner;

    m = BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 3));

    if (effect->frame >= effect->fadeStart) {
        fade = FADE_PROGRESS(effect, 0x1000);
    } else {
        fade = 0;
    }

    outer.word = 0x785858;
    inner.word = 0x280202;
    SetFarColor(0, 0, 0);
    DpqColor(&outer.rgb, fade, &fadedOuter.rgb);
    DpqColor(&inner.rgb, fade, &fadedInner.rgb);

    if (m->t[2] > 0) {
        MagicDrawRingQuad(TIFA_CTX, CIRCLE_POINTS, fadedOuter.word, fadedInner.word);
    }

    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }

    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel >> 2;
        effect->frame++;
    }
}

// A flat, level ring of yellow light that grows at a constant speed and fades.
void MagicDrawShockwave(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    PLACE_MODEL(rot, mat, scale, effect->pos, effect->scale);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicShockwaveModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = FADE_PROGRESS(effect, 0x1000);
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->frame++;
    }
}

// The same, but it grows more and more slowly.
void MagicDrawShockwaveDamped(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    TifaBlastEffect* effect = &CURRENT_EFFECT->blast;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    PLACE_MODEL(rot, mat, scale, effect->pos, effect->scale);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicShockwaveModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= effect->fadeStart) {
        SCRATCH_MODEL->color = FADE_PROGRESS(effect, 0x1000);
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->scaleVel;
        effect->scaleVel -= effect->scaleVel / effect->rotYVel;
        effect->frame++;
    }
}

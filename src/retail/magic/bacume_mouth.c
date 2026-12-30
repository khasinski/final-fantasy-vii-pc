//! PSYQ=3.3 CC1=2.6.3
#include "bacume.h"

#define MOUTH_FRAMES 36
#define FADE_FRAMES 6

extern s16 g_MagicMouthLevel;
extern VECTOR g_MagicMouthScale;
ModelRenderDesc g_MagicMouth;

// Fades in and out, and shakes the camera. The level goes six steps up but only five down, a mistake of the original:
// the next mouth starts a step brighter.
void MagicDrawMouth(void) {
    MATRIX matrix;
    MATRIX view;
    MagicSuctionEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&effect->rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicMouthScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicMouth.clut = effect->frame % 5 * 192;
    g_MagicMouth.color = g_MagicMouthLevel * 112 / FADE_FRAMES;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMouth, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < FADE_FRAMES) {
            g_MagicMouthLevel++;
        }
        if (effect->frame >= MOUTH_FRAMES - FADE_FRAMES + 1) {
            g_MagicMouthLevel--;
        }
        g_BattleCameraTarget.vy += effect->frame % 2 * 64 - 32;
        if (++effect->frame == MOUTH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

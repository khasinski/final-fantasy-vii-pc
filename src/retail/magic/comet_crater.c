//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"

#define CRATER_FLASH_FRAMES 10
#ifndef CRATER_FADE_FRAMES
#define CRATER_FADE_FRAMES 15
#define CRATER_START_SCALE 2560
#define CRATER_GROWTH(frame) ((frame) * 5632 / (CRATER_FLASH_FRAMES + CRATER_FADE_FRAMES))
#endif

extern ModelRenderDesc g_MagicCrater;
extern MATRIX g_MagicCraterMatrix;
extern s32 g_MagicCraterDomeModel[];
extern s32 g_MagicCraterBlastModel[];

// The blast spreads over the ground: out of white in ten frames, then into black.
void MagicDrawCrater(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MATRIX* view = SCRATCH_MATRIX;
    s32 fade = effect->frame;

    if (fade < CRATER_FLASH_FRAMES) {
        g_MagicCrater.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicCrater.color = -(fade * 4096) / CRATER_FLASH_FRAMES + 4096;
        SetFarColor(255, 255, 255);
    } else {
        fade -= CRATER_FLASH_FRAMES;
        if (fade < 0) {
            g_MagicCrater.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            g_MagicCrater.color = 0;
        } else if (fade < CRATER_FADE_FRAMES) {
            g_MagicCrater.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            g_MagicCrater.color = fade * 4096 / CRATER_FADE_FRAMES;
            SetFarColor(0, 0, 0);
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    g_MagicCraterMatrix.m[0][0] = g_MagicCraterMatrix.m[1][1] = g_MagicCraterMatrix.m[2][2] =
        CRATER_GROWTH(effect->frame) + CRATER_START_SCALE;
    g_MagicCraterMatrix.t[0] = effect->pos.vx;
    g_MagicCraterMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicCraterMatrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    g_MagicCrater.model = g_MagicCraterDomeModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCrater, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicCrater.model = g_MagicCraterBlastModel;
    g_MagicCrater.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCrater, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicShockwave;
MATRIX g_MagicShockwaveMatrix;
extern ModelRenderDesc g_MagicGlare;
extern ModelRenderDesc g_MagicPortal;
extern MATRIX g_MagicPortalMatrix;
extern MATRIX* g_MagicPortalView;

#define RING_WORK ((MatrixScaleWork*)PSX_SCRATCHPAD(0x000))

// A ring that grows, rises and turns while it fades in and out.
void MagicDrawRing(void) {
    VECTOR* scale = &RING_WORK->scale;
    MATRIX* matrix = &RING_WORK->matrix;
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 5) {
        g_MagicRing.color = -(frame << 12) / 5 + 0x1000;
    } else {
        frame -= 5;
        if (frame < 0) { // never
            g_MagicRing.color = 0;
        } else if (frame < 5) {
            g_MagicRing.color = (frame << 12) / 5;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = (effect->scale * ((effect->frame << 11) / 10 + 0x1000)) >> 12;
    RotMatrix(&effect->rotation, matrix);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_MagicView, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->rotation.vy += 128;
        effect->pos.vy -= 50;
    }
}

void MagicDrawShockwave(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 phase;

    if (frame < 5) {
        g_MagicShockwave.color = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            g_MagicShockwave.color = (frame << 12) / 10;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    phase = (effect->frame << 12) / 15;
    phase = phase / 4;
    g_MagicShockwaveMatrix.m[0][0] = g_MagicShockwaveMatrix.m[1][1] = g_MagicShockwaveMatrix.m[2][2] = rsin(phase) * 3;
    CompMatrix(&g_MagicView, &g_MagicShockwaveMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShockwave, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawGlare(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < 5) {
        g_MagicGlare.color = 0;
        scale = (frame << 14) / 5;
    } else {
        frame -= 5;
        if (frame < 5) {
            g_MagicGlare.color = (frame << 12) / 5;
            scale = 0x4000;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGlare, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The dark circular portal opens behind Odin and closes again.
void MagicDrawPortal(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 ratio;
    s32 scale;

    if (frame < 15) {
        ratio = (frame << 12) / 15;
        scale = (ratio * 0xC00) >> 12;
    } else {
        frame -= 15;
        if (frame < 110) {
            scale = 0xC00;
        } else {
            frame -= 110;
            if (frame < 60) {
                ratio = (frame << 12) / 60;
                scale = ((FP12_ONE - ratio) * 0xC00) >> 12;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicPortalMatrix.m[0][0] = g_MagicPortalMatrix.m[1][1] = g_MagicPortalMatrix.m[2][2] = scale;
    CompMatrix(&g_MagicView, &g_MagicPortalMatrix, g_MagicPortalView);
    SetRotMatrix(g_MagicPortalView);
    SetTransMatrix(g_MagicPortalView);
    SetFarColor(0, 0, 0);
    g_BattlePrim = MagicAddPortalPrims(&g_MagicPortal, (OT_TYPE*)g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

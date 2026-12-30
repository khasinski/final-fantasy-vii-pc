//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

extern ModelRenderDesc g_MagicUpperClouds;
extern ModelRenderDesc g_MagicLowerClouds;
extern MATRIX g_MagicUpperCloudsMatrix;
extern MATRIX g_MagicLowerCloudsMatrix;
extern TILE g_MagicSky[2]; // by frame: the blue behind the clouds
extern CVECTOR g_MagicSkyColor;
extern s32 g_MagicSkyIndex;
POLY_G4 g_MagicMorphStripes[4][16]; // made ready, never drawn

// Two flat layers of clouds, seen from below: first dark, then they light up and turn while a hole opens in their
// middle and shows the blue sky. The lower layer also drifts while the game is paused.
void MagicUpdateMorph(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    s32 frame;
    s32 progress;
    s32 i, j;

    if (!g_BattlePaused && effect->frame == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                setlen(&g_MagicMorphStripes[i][j], 8);
                PRIM_WORD(g_MagicMorphStripes[i][j].r0) = G4_CODE_TRANS | 0xFFC040;
                PRIM_WORD(g_MagicMorphStripes[i][j].r1) = 0;
                PRIM_WORD(g_MagicMorphStripes[i][j].r2) = G4_CODE_TRANS | 0xFFC040;
                PRIM_WORD(g_MagicMorphStripes[i][j].r3) = 0;
                if (j > 0) {
                    CatPrim(&g_MagicMorphStripes[i][j - 1], &g_MagicMorphStripes[i][j]);
                }
            }
        }
    }
    frame = effect->frame;
    if (frame < 20) {
        g_MagicUpperClouds.color = g_MagicLowerClouds.color = 0xC00;
        g_MagicLowerCloudsMatrix.t[0] += 5;
    } else if ((frame -= 20) < 15) {
        // Never read, like the level that MagicUpdateAttack computes with the same division; the original still runs
        // a part of it, the sign of the dividend, before the test of the frame.
        progress = (frame << 12) / 15;
        if (frame < 5) {
            g_MagicUpperClouds.color = g_MagicLowerClouds.color = 0xC00 + ((((frame << 12) / 5) * -0xC00) >> 12);
        } else {
            g_MagicLowerClouds.color = g_MagicUpperClouds.color = 0;
        }
        if (!g_BattlePaused) {
            RotMatrixY(8, &g_MagicUpperCloudsMatrix);
            RotMatrixY(-8, &g_MagicLowerCloudsMatrix);
            PRIM_WORD(g_MagicSkyColor) = 0xFF8000;
            MagicMorphVertices(g_MagicUpperCloudsModel, g_MagicUpperCloudsShape, g_MagicUpperCloudsDeltas,
                               g_MagicMorphLevel);
            MagicMorphVertices(g_MagicLowerCloudsModel, g_MagicLowerCloudsShape, g_MagicLowerCloudsDeltas,
                               g_MagicMorphLevel);
        }
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetFarColor(0, 0, 0);
    CompMatrix(&g_MagicView, &g_MagicUpperCloudsMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicUpperClouds, g_CurrentDb->ot, 12, g_BattlePrim);
    CompMatrix(&g_MagicView, &g_MagicLowerCloudsMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicLowerClouds, g_CurrentDb->ot, 12, g_BattlePrim);
    g_MagicSkyColor.cd = PRIM_TILE;
    PRIM_WORD(g_MagicSky[g_MagicSkyIndex].r0) = PRIM_WORD(g_MagicSkyColor);
    AddPrim(OT_BACK, &g_MagicSky[g_MagicSkyIndex]);
    g_MagicSkyIndex ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

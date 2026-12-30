//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"
#include "effect_prims.h"

// Darkens the sky of this page by three quarters of the fade.
#define FADE_SKY(fade)                                                                                                 \
    fade = (fade * 0xC00) >> 12;                                                                                       \
    SetFarColor(0, 0, 0);                                                                                              \
    DpqColor(&g_MagicSkyColor, fade, (CVECTOR*)&sky);                                                                  \
    DpqColor(&g_MagicHorizonColor, fade, (CVECTOR*)&horizon);                                                          \
    PRIM_WORD(g_MagicSkyTiles[g_MagicSkyPage].r0) = (sky & 0xFFFFFF) | (PRIM_TILE << 24);                              \
    PRIM_WORD(g_MagicSkyUpper[g_MagicSkyPage].r2) = PRIM_WORD(g_MagicSkyUpper[g_MagicSkyPage].r3) =                    \
        PRIM_WORD(g_MagicSkyLower[g_MagicSkyPage].r0) = PRIM_WORD(g_MagicSkyLower[g_MagicSkyPage].r1) =                \
            (horizon & 0xFFFFFF) | G4_CODE_TRANS

// The land far below drifts by under the shadow of the flying ground, and darkens at the end.
void MagicDrawTerrainPatch(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 t;

    if (effect->frame == 0) {
        g_MagicTerrainWork->rotation.vx = 0;
        g_MagicTerrainWork->rotation.vy = 0x400;
        g_MagicTerrainWork->rotation.vz = 0;
        RotMatrixYXZ(&g_MagicTerrainWork->rotation, &g_MagicTerrainMatrix);
        g_MagicTerrainMatrix.t[0] = 1000;
        g_MagicTerrainMatrix.t[1] = 5000;
        g_MagicTerrainMatrix.t[2] = 0;
        g_MagicTerrainWork->scale.vx = g_MagicTerrainWork->scale.vy = g_MagicTerrainWork->scale.vz = 0x3800;
        ScaleMatrix(&g_MagicTerrainMatrix, &g_MagicTerrainWork->scale);
    }

    frame = effect->frame;
    if (frame < BRIGHT_FRAMES) {
        g_MagicTerrainPatchDesc.color = 0;
    } else {
        frame -= BRIGHT_FRAMES;
        if (frame < DARKEN_FRAMES) {
            t = (frame << 12) / DARKEN_FRAMES;
            g_MagicTerrainPatchDesc.color = (t * 0xC00) >> 12;
        } else {
            frame -= DARKEN_FRAMES;
            if (frame < 0) { // never: the part that lights it up again has no frames
                t = 0x1000 - (frame << 12) / DARKEN_FRAMES;
                g_MagicTerrainPatchDesc.color = (t * 0xC00) >> 12;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }

    CompMatrix(&g_MagicView, &g_MagicTerrainMatrix, &g_MagicTerrainWork->matrix);
    SetRotMatrix(&g_MagicTerrainWork->matrix);
    SetTransMatrix(&g_MagicTerrainWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicTerrainPatchDesc, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);

    CompMatrix(&g_MagicView, &g_MagicShadowMatrix, &g_MagicTerrainWork->matrix);
    SetRotMatrix(&g_MagicTerrainWork->matrix);
    SetTransMatrix(&g_MagicTerrainWork->matrix);
    BattleAddDrawModePrim(&g_CurrentDb->ot[0xFFD], BLEND_ADD);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShadowDesc, &g_CurrentDb->ot[0xFFD], 0, g_BattlePrim);
    BattleAddDrawModePrim(&g_CurrentDb->ot[0xFFD], BLEND_SUBTRACT);

    if (!g_BattlePaused) {
        effect->frame++;
        t = (effect->frame << 12) / (BRIGHT_FRAMES + DARKEN_FRAMES);
        g_MagicTerrainMatrix.t[0] = (-(t * 2000) >> 12) + 1000;
        g_MagicTerrainMatrix.t[1] = 5000;
        g_MagicTerrainMatrix.t[2] = 0;
    }
}

// The sky behind the land: a tile, and a gradient on both sides of the horizon.
void MagicDrawSky(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    u32 sky; // both hold a CVECTOR; declared as one they change the code
    u32 horizon;
    s32 i;

    if (frame >= BRIGHT_FRAMES) {
        frame -= BRIGHT_FRAMES;
        if (frame < DARKEN_FRAMES) {
            t = (frame << 12) / DARKEN_FRAMES;
            FADE_SKY(t);
        } else {
            frame -= DARKEN_FRAMES;
            if (frame < 15) {
                t = 0x1000 - (frame << 12) / 15;
                FADE_SKY(t);
            } else {
                frame -= 15;
                if (frame < 95) {
                    if (frame == 0) {
                        for (i = 0; i < 2; i++) {
                            PRIM_WORD(g_MagicSkyTiles[i].r0) = PRIM_WORD(g_MagicSkyColor) | (PRIM_TILE << 24);
                            PRIM_WORD(g_MagicSkyUpper[i].r2) = PRIM_WORD(g_MagicSkyUpper[i].r3) =
                                PRIM_WORD(g_MagicSkyLower[i].r0) = PRIM_WORD(g_MagicSkyLower[i].r1) =
                                    PRIM_WORD(g_MagicHorizonColor) | G4_CODE_TRANS;
                        }
                    }
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
    }

    AddPrim(OT_BACK, &g_MagicSkyTiles[g_MagicSkyPage]);
    g_MagicSkyWork->matrix = g_MagicView;
    BattleMatrixBillboardY(&g_MagicSkyWork->matrix);
    g_MagicSkyWork->scale.vx = g_MagicSkyWork->scale.vy = g_MagicSkyWork->scale.vz = 0x3800;
    ScaleMatrix(&g_MagicSkyWork->matrix, &g_MagicSkyWork->scale);
    SetRotMatrix(&g_MagicSkyWork->matrix);
    SetTransMatrix(&g_MagicSkyWork->matrix);
    RotTransPers3(&g_MagicHorizonPoint, &g_MagicSkyTopPoint, &g_MagicSkyBottomPoint, (s32*)&g_MagicSkyWork->xy[0],
                  (s32*)&g_MagicSkyWork->xy[1], (s32*)&g_MagicSkyWork->xy[2], &g_MagicSkyWork->p,
                  &g_MagicSkyWork->flag);
    g_MagicSkyUpper[g_MagicSkyPage].y0 = g_MagicSkyUpper[g_MagicSkyPage].y1 = g_MagicSkyWork->xy[1].vy;
    g_MagicSkyUpper[g_MagicSkyPage].y2 = g_MagicSkyUpper[g_MagicSkyPage].y3 = g_MagicSkyWork->xy[0].vy;
    g_MagicSkyLower[g_MagicSkyPage].y0 = g_MagicSkyLower[g_MagicSkyPage].y1 = g_MagicSkyWork->xy[0].vy;
    g_MagicSkyLower[g_MagicSkyPage].y2 = g_MagicSkyLower[g_MagicSkyPage].y3 = g_MagicSkyWork->xy[2].vy;
    AddPrim(&g_CurrentDb->ot[0xFFC], &g_MagicSkyUpper[g_MagicSkyPage]);
    AddPrim(&g_CurrentDb->ot[0xFFC], &g_MagicSkyLower[g_MagicSkyPage]);
    g_MagicSkyPage ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

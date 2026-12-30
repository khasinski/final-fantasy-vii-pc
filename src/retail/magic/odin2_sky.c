//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"
#include "effect_prims.h"
#include "view.h"

extern SpriteRenderDesc g_MagicClouds;
extern s32 g_MagicCloudShift;
extern SpriteRenderDesc g_MagicMoon;
extern ModelRenderDesc g_MagicHorizon;
extern MATRIX g_MagicHorizonMatrix;
extern MATRIX* g_MagicHorizonView; // in the scratchpad
extern SpriteRenderDesc g_MagicFog;
extern MATRIX g_MagicFogMatrix;
extern s32 g_MagicFogShift;

// The clouds and the moon are there for 135 frames, then they stand behind Odin while he waits in the sky.
#define FADE_IN_FRAMES 10
#define SKY_FRAMES 135

// Three sheets side by side that drift to the left.
void MagicDrawClouds(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    MATRIX* matrix;

    if (frame < FADE_IN_FRAMES) {
        g_MagicClouds.color.r = g_MagicClouds.color.g = g_MagicClouds.color.b =
            (((frame << 12) / FADE_IN_FRAMES) << 7) >> 12;
    } else {
        frame -= FADE_IN_FRAMES;
        if (frame < SKY_FRAMES - FADE_IN_FRAMES) {
            PRIM_WORD(g_MagicClouds.color) = FT4_GREY_TRANS;
        } else {
            frame -= SKY_FRAMES - FADE_IN_FRAMES;
            if (frame < WAIT_LENGTH) {
                if (frame == 0) {
                    effect->pos.vx = 0;
                    effect->pos.vy = -4900;
                    effect->pos.vz = -7692;
                }
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    matrix = MagicSetSpriteMatrix(&effect->pos, 0x2000, 0);
    matrix->t[0] += g_MagicCloudShift;
    SetTransMatrix(matrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicClouds, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
    matrix->t[0] -= 0x1000;
    SetTransMatrix(matrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicClouds, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
    matrix->t[0] += 0x2000;
    SetTransMatrix(matrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicClouds, &g_CurrentDb->ot[0xFFE], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        g_MagicCloudShift -= 16;
    }
}

void MagicDrawMoon(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame >= SKY_FRAMES) {
        frame -= SKY_FRAMES;
        if (frame < WAIT_LENGTH) {
            if (frame == 0) {
                effect->pos.vx = 0;
                effect->pos.vy = -4900;
                effect->pos.vz = -7692;
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    MagicSetSpriteMatrix(&effect->pos, 0x2000, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicMoon, OT_BACK, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawHorizon(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;

    CompMatrix(&g_MagicView, &g_MagicHorizonMatrix, g_MagicHorizonView);
    SetRotMatrix(g_MagicHorizonView);
    SetTransMatrix(g_MagicHorizonView);
    g_BattlePrim = BattleModelAddPrims(&g_MagicHorizon, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= LOAD_LENGTH) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Three sheets again, in front of the scene. They drift to the right and fade in after 35 frames.
void MagicDrawFog(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 level;

    if (frame < 35) {
        PRIM_WORD(g_MagicFog.color) = FT4_CODE_TRANS;
    } else {
        frame -= 35;
        if (frame < 10) {
            level = (((frame << 12) / 10) << 6) >> 12;
            g_MagicFog.color.r = level;
            g_MagicFog.color.g = level;
            g_MagicFog.color.b = level;
        } else if ((frame -= 10) < 15) {
            level = 0x40;
            g_MagicFog.color.r = level;
            g_MagicFog.color.g = level;
            g_MagicFog.color.b = level;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    MagicSetMatrixPosition(&effect->pos, 0, &g_MagicFogMatrix);
    SetRotMatrix(&g_MagicFogMatrix);
    g_MagicFogMatrix.t[0] += g_MagicFogShift;
    SetTransMatrix(&g_MagicFogMatrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFog, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    g_MagicFogMatrix.t[0] += 0x800;
    SetTransMatrix(&g_MagicFogMatrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFog, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    g_MagicFogMatrix.t[0] += 0x800;
    SetTransMatrix(&g_MagicFogMatrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFog, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        g_MagicFogShift += 8;
        if (g_MagicFogShift >= -0x400) {
            g_MagicFogShift -= 0x800;
        }
    }
}

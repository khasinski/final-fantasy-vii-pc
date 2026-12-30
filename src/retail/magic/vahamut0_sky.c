//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

#define PLANET_SPIN 0
#define CLOUD_SPIN -4

// Draws the planet and the shell of clouds that turns around it. After 110 frames they are black for 90, the night, and
// fade in again while the sun comes up.
void MagicDrawPlanet(void) {
    Vahamut0Planet* effect = (Vahamut0Planet*)CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 110) {
        g_MagicPlanetModel.color = g_MagicCloudModel.color = 0;
    } else {
        frame -= 110;
        if (frame < 90) {
            g_MagicPlanetModel.color = g_MagicCloudModel.color = 0x1000;
        } else {
            frame -= 90;
            if (frame < 55) {
                g_MagicPlanetModel.color = g_MagicCloudModel.color = 0x1000 - (frame << 12) / 55;
            } else {
                frame -= 55;
                if (frame < 295) {
                    g_MagicPlanetModel.color = g_MagicCloudModel.color = 0;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
    }

    RotMatrixYXZ(&effect->planetRot, &g_MagicPlanetWork->matrix);
    g_MagicPlanetWork->matrix.t[0] = g_MagicPlanetWork->matrix.t[1] = g_MagicPlanetWork->matrix.t[2] = 0;
    ScaleMatrix(&g_MagicPlanetWork->matrix, &g_MagicPlanetScale);
    CompMatrix(&g_MagicView, &g_MagicPlanetWork->matrix, &g_MagicPlanetWork->matrix);
    SetRotMatrix(&g_MagicPlanetWork->matrix);
    SetTransMatrix(&g_MagicPlanetWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicPlanetModel, &g_CurrentDb->ot[0xFFC], 0, g_BattlePrim);

    RotMatrixYXZ(&effect->cloudRot, &g_MagicPlanetWork->matrix);
    g_MagicPlanetWork->matrix.t[0] = g_MagicPlanetWork->matrix.t[1] = g_MagicPlanetWork->matrix.t[2] = 0;
    ScaleMatrix(&g_MagicPlanetWork->matrix, &g_MagicCloudScale);
    CompMatrix(&g_MagicView, &g_MagicPlanetWork->matrix, &g_MagicPlanetWork->matrix);
    SetRotMatrix(&g_MagicPlanetWork->matrix);
    SetTransMatrix(&g_MagicPlanetWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCloudModel, &g_CurrentDb->ot[0xFFB], 0, g_BattlePrim);

    if (!g_BattlePaused) {
        effect->frame++;
        effect->planetRot.vy += PLANET_SPIN;
        effect->cloudRot.vy += CLOUD_SPIN;
    }
}

// The sky behind the stars; it turns with the camera but does not come nearer.
void MagicDrawSkyModel(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;

    MulMatrix0(&g_MagicView, &g_MagicSkyMat, g_MagicSkyWork);
    ScaleMatrixL(g_MagicSkyWork, &g_MagicSkyScale);
    SetRotMatrix(g_MagicSkyWork);
    SetTransMatrix(&g_MagicSkyMat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSkyModel, OT_BACK, 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= SPACE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

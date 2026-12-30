//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A dome over the place of the summon that grows for 30 frames, fading in the last 10: two copies that turn against
// each other, and a ring that widens upwards from its rim.
void MagicDrawDome(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 t;
    s32 fade;
    s32 scale;

    if (frame < 0) {
        // This phase, in which it would appear, has a length of 0 frames.
        t = (frame << 12) / 0;
        fade = 0x1000 - t;
    } else {
        if (frame < 20) {
            fade = 0;
        } else {
            frame -= 20;
            if (frame >= 10) {
                slot->state = EFFECT_DONE;
                return;
            }
            t = (frame << 12) / 10;
            fade = t;
        }
    }

    frame = slot->frame;
    if (frame < 30) {
        scale = (MagicEaseCamera((frame << 12) / 30, 0x2FF) * 0x1400) >> 12;
    } else {
        frame -= 30;
        if (frame < 0) { // this phase, in which it would keep its size, has a length of 0 frames
            scale = 0x1400;
        }
    }

    SetFarColor(0, 0, 0);
    g_MagicDomeScale = scale;
    g_MagicDomeWork->scale.vx = g_MagicDomeWork->scale.vy = g_MagicDomeWork->scale.vz = scale;

    CompMatrix(&g_MagicView, &g_MagicDomeMatA, &g_MagicDomeWork->matrix);
    ScaleMatrix(&g_MagicDomeWork->matrix, &g_MagicDomeWork->scale);
    g_MagicDomeModel.color = fade;
    SetRotMatrix(&g_MagicDomeWork->matrix);
    SetTransMatrix(&g_MagicDomeWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDomeModel, g_CurrentDb->ot, 12, g_BattlePrim);

    CompMatrix(&g_MagicView, &g_MagicDomeMatB, &g_MagicDomeWork->matrix);
    ScaleMatrix(&g_MagicDomeWork->matrix, &g_MagicDomeWork->scale);
    g_MagicDomeModel.color = fade / 2 + 0x800;
    SetRotMatrix(&g_MagicDomeWork->matrix);
    SetTransMatrix(&g_MagicDomeWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDomeModel, g_CurrentDb->ot, 12, g_BattlePrim);

    CompMatrix(&g_MagicView, &g_MagicDomeRingMat, &g_MagicDomeWork->matrix);
    ScaleMatrix(&g_MagicDomeWork->matrix, &g_MagicDomeWork->scale);
    g_MagicDomeRingModel.color = fade;
    SetRotMatrix(&g_MagicDomeWork->matrix);
    SetTransMatrix(&g_MagicDomeWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDomeRingModel, g_CurrentDb->ot, 12, g_BattlePrim);

    if (!g_BattlePaused) {
        RotMatrixY(0x40, &g_MagicDomeMatA);
        RotMatrixY(-0x40, &g_MagicDomeMatB);
        slot->frame++;
    }
}

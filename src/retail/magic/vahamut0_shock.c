//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

// The ring of the explosion on the planet, where the shaft ends: grows for 30 frames and fades after the first five.
void MagicDrawShock(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < 5) {
        g_MagicShockModel.color = 0;
    } else {
        frame -= 5;
        if (frame < 25) {
            frame = (frame << 12) / 25;
            g_MagicShockModel.color = frame;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    frame = (effect->frame << 12) / 30;
    scale = (frame * 0x1800) >> 12;
    g_MagicShockWork->scale.vx = g_MagicShockWork->scale.vy = g_MagicShockWork->scale.vz = scale;
    RotMatrixYXZ(&g_MagicShockRot, &g_MagicShockWork->matrix);
    g_MagicShockWork->matrix.t[0] = 0;
    g_MagicShockWork->matrix.t[1] = -3536;
    g_MagicShockWork->matrix.t[2] = -3536;
    ScaleMatrix(&g_MagicShockWork->matrix, &g_MagicShockWork->scale);
    CompMatrix(&g_MagicView, &g_MagicShockWork->matrix, &g_MagicShockWork->matrix);
    SetRotMatrix(&g_MagicShockWork->matrix);
    SetTransMatrix(&g_MagicShockWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicShockModel, &g_CurrentDb->ot[0xFF9], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The smaller disc behind it, subtracted from the picture: it grows for 40 frames.
void MagicDrawDarkDisc(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 scale = (((effect->frame << 12) / 40) * 0x2000) >> 12;

    g_MagicDarkDiscWork->scale.vx = g_MagicDarkDiscWork->scale.vy = g_MagicDarkDiscWork->scale.vz = scale;
    RotMatrixYXZ(&g_MagicDarkDiscRot, &g_MagicDarkDiscWork->matrix);
    g_MagicDarkDiscWork->matrix.t[0] = 0;
    g_MagicDarkDiscWork->matrix.t[1] = -3536;
    g_MagicDarkDiscWork->matrix.t[2] = -3536;
    ScaleMatrix(&g_MagicDarkDiscWork->matrix, &g_MagicDarkDiscWork->scale);
    CompMatrix(&g_MagicView, &g_MagicDarkDiscWork->matrix, &g_MagicDarkDiscWork->matrix);
    SetRotMatrix(&g_MagicDarkDiscWork->matrix);
    SetTransMatrix(&g_MagicDarkDiscWork->matrix);
    SetFarColor(0, 0, 0);
    BattleAddDrawModePrim(&g_CurrentDb->ot[0xFFA], BLEND_ADD);
    g_BattlePrim = BattleModelAddPrims(&g_MagicDarkDiscModel, &g_CurrentDb->ot[0xFFA], 0, g_BattlePrim);
    BattleAddDrawModePrim(&g_CurrentDb->ot[0xFFA], BLEND_SUBTRACT);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

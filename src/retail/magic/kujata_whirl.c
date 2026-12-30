//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A bowl without a bottom that turns. It grows and fades in for 10 frames and fades out in the last 10 of 40.
void MagicDrawWhirl(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 t;
    s32 scale;

    if (frame < 10) {
        t = (frame << 12) / 10;
        g_MagicWhirlModel.color = 0x1000 - t;
    } else {
        frame -= 10;
        if (frame < 20) {
            g_MagicWhirlModel.color = 0;
        } else {
            frame -= 20;
            if (frame < 10) {
                t = (frame << 12) / 10;
                g_MagicWhirlModel.color = t;
            } else {
                slot->state = EFFECT_DONE;
                return;
            }
        }
    }

    frame = slot->frame;
    if (frame < 10) {
        t = (frame << 12) / 10;
        scale = (t * 0x1200) >> 12;
    } else {
        frame -= 10;
        if (frame < 30) {
            scale = 0x1200;
        } else {
            frame -= 30;
            // The third phase, in which it would shrink, has a length of 0 frames.
            if (frame < 0) {
                t = (frame << 12) / 0;
                scale = 0x1200 + ((t * -0x1200) >> 12);
            }
        }
    }

    RotMatrixYXZ(&slot->rot, &g_MagicWhirlWork->matrix);
    g_MagicWhirlWork->matrix.t[0] = slot->pos.vx;
    g_MagicWhirlWork->matrix.t[1] = slot->pos.vy;
    g_MagicWhirlWork->matrix.t[2] = slot->pos.vz;
    g_MagicWhirlWork->scale.vx = g_MagicWhirlWork->scale.vy = g_MagicWhirlWork->scale.vz = scale;
    ScaleMatrix(&g_MagicWhirlWork->matrix, &g_MagicWhirlWork->scale);
    CompMatrix(&g_MagicView, &g_MagicWhirlWork->matrix, &g_MagicWhirlWork->matrix);
    SetRotMatrix(&g_MagicWhirlWork->matrix);
    SetTransMatrix(&g_MagicWhirlWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicWhirlModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->rot.vy += 0x50;
        slot->frame++;
    }
}

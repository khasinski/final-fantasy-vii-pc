//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A blue ray of light, white at its beginning inside the crystal. It points outwards, from steeply up to a little down,
// widens in three frames and fades in three.
void MagicDrawIceRay(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame;
    s32 t;

    g_MagicIceRayWork->scale.vy = g_MagicIceRayWork->scale.vz = 0x4000;
    frame = slot->frame;
    if (frame < 3) {
        t = (frame << 12) / 3;
        g_MagicIceRayWork->scale.vx = (t * 0x4000) >> 12;
        g_MagicIceRayModel.color = 0;
    } else {
        frame -= 3;
        if (frame < 3) {
            g_MagicIceRayWork->scale.vx = 0x4000;
            t = (frame << 12) / 3;
            g_MagicIceRayModel.color = t;
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }

    RotMatrixYXZ(&slot->rot, &g_MagicIceRayWork->matrix);
    g_MagicIceRayWork->matrix.t[0] = slot->pos.vx;
    g_MagicIceRayWork->matrix.t[1] = slot->pos.vy;
    g_MagicIceRayWork->matrix.t[2] = slot->pos.vz;
    ScaleMatrix(&g_MagicIceRayWork->matrix, &g_MagicIceRayWork->scale);
    CompMatrix(&g_MagicView, &g_MagicIceRayWork->matrix, &g_MagicIceRayWork->matrix);
    SetRotMatrix(&g_MagicIceRayWork->matrix);
    SetTransMatrix(&g_MagicIceRayWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicIceRayModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

void MagicSpawnIceRays(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIceRay)];
            child->pos.vx = 0;
            child->pos.vy = -1000;
            child->pos.vz = 0;
            child->rot.vx = rand() % 1024 + 256;
            child->rot.vy = rand() & 0xFFF;
            child->rot.vz = 0;
        }
        slot->frame++;
        if (slot->frame >= 5) {
            slot->state = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A ray of light that stands on the rim of the dome and leans outwards.
void MagicDrawRay(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame;
    s32 t;

    g_MagicRayWork->scale.vy = g_MagicRayWork->scale.vz = 0x2000;
    frame = slot->frame;
    if (frame < 3) {
        t = (frame << 12) / 3;
        g_MagicRayWork->scale.vx = (t * 0x2000) >> 12;
        g_MagicRayModel.color = 0;
    } else {
        frame -= 3;
        if (frame < 5) {
            g_MagicRayWork->scale.vx = 0x2000;
            t = (frame << 12) / 5;
            g_MagicRayModel.color = t;
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }

    RotMatrixYXZ(&slot->rot, &g_MagicRayWork->matrix);
    g_MagicRayWork->matrix.t[0] = (slot->pos.vx * g_MagicDomeScale) >> 12;
    g_MagicRayWork->matrix.t[1] = 0;
    g_MagicRayWork->matrix.t[2] = ((slot->pos.vz * g_MagicDomeScale) >> 12) + KUJATA_SUMMON_Z;
    CompMatrix(&g_MagicView, &g_MagicRayWork->matrix, &g_MagicRayWork->matrix);
    ScaleMatrix(&g_MagicRayWork->matrix, &g_MagicRayWork->scale);
    SetRotMatrix(&g_MagicRayWork->matrix);
    SetTransMatrix(&g_MagicRayWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRayModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

void MagicSpawnRays(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 i;
    s32 angle;

    if (!g_BattlePaused) {
        for (i = 0; i < 1; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            angle = rand() & 0xFFF;
            child->pos.vx = (rsin(angle) * 4380) >> 12;
            child->pos.vz = (rcos(angle) * 4380) >> 12;
            child->rot.vx = -0x100;
            child->rot.vy = angle;
            child->rot.vz = 0;
        }
        slot->frame++;
        if (slot->frame >= 20) {
            slot->state = EFFECT_DONE;
        }
    }
}

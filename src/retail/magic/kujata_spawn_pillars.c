//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A tube that gets wider upwards. It turns and grows for 15 frames, the first five fade it in and the last five out.
void MagicUpdatePillar(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 t;
    s32 width;
    s32 height;

    if (frame < 5) {
        t = (frame << 12) / 5;
        g_MagicPillarModel.color = 0x1000 - t;
    } else {
        frame -= 5;
        if (frame < 5) {
            g_MagicPillarModel.color = 0;
        } else {
            frame -= 5;
            if (frame >= 5) {
                slot->state = EFFECT_DONE;
                return;
            }
            t = (frame << 12) / 5;
            g_MagicPillarModel.color = t;
        }
    }

    frame = slot->frame;
    if (frame < 15) {
        t = (frame << 12) / 15;
        width = (t * 0x2000) >> 12;
        height = (t * 0x1800) >> 12;
    } else {
        frame -= 15;
        if (frame < 0) { // this phase, in which it would keep its size, has a length of 0 frames
            width = 0x2000;
            height = 0x1800;
        }
    }

    RotMatrixYXZ(&slot->rot, &g_MagicPillarWork->matrix);
    g_MagicPillarWork->matrix.t[0] = slot->pos.vx;
    g_MagicPillarWork->matrix.t[1] = slot->pos.vy;
    g_MagicPillarWork->matrix.t[2] = slot->pos.vz;
    g_MagicPillarWork->scale.vx = g_MagicPillarWork->scale.vz = width;
    g_MagicPillarWork->scale.vy = height;
    ScaleMatrix(&g_MagicPillarWork->matrix, &g_MagicPillarWork->scale);
    CompMatrix(&g_MagicView, &g_MagicPillarWork->matrix, &g_MagicPillarWork->matrix);
    SetRotMatrix(&g_MagicPillarWork->matrix);
    SetTransMatrix(&g_MagicPillarWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicPillarModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->rot.vy += 0x50;
        slot->frame++;
    }
}

void MagicSpawnPillars(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        if ((slot->frame & 1) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePillar)];
            angle = rand() & 0xFFF;
            radius = rand() % 500 + 1000;
            child->pos.vx = (radius * rsin(angle)) >> 12;
            child->pos.vy = 0;
            child->pos.vz = (radius * rcos(angle)) >> 12;
            child->rot.vx = child->rot.vy = child->rot.vz = 0;
        }
        slot->frame++;
        if (slot->frame >= KUJATA_PILLAR_FRAMES) {
            slot->state = EFFECT_DONE;
            slot->rot.vy += 0x40; // without effect: the slot is done
        }
    }
}

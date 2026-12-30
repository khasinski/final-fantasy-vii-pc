//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A white disc that is seen for two frames, in the second half as bright. In the first frame its size is still 0.
void MagicDrawFlash(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 scale;
    s32 t;

    if (frame < 1) {
        t = (frame << 12) / 1;
        scale = (slot->scale * t) >> 12;
        g_MagicFlashModel.color = 0;
    } else {
        frame -= 1;
        if (frame < 2) {
            t = (frame << 12) / 2;
            scale = slot->scale;
            g_MagicFlashModel.color = t;
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }

    g_MagicFlashMat.m[0][0] = g_MagicFlashMat.m[1][1] = g_MagicFlashMat.m[2][2] = scale;
    g_MagicFlashMat.t[0] = slot->pos.vx;
    g_MagicFlashMat.t[1] = slot->pos.vy;
    SetRotMatrix(&g_MagicFlashMat);
    SetTransMatrix(&g_MagicFlashMat);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlashModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

// Flashes all over the screen, one in every second frame
void MagicSpawnFlashes(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 frame;

    if (!g_BattlePaused) {
        frame = slot->frame;
        if (frame >= KUJATA_STRIKE_FRAMES) {
            frame -= KUJATA_STRIKE_FRAMES;
            if (frame < 62) {
                if ((frame & 1) == 0) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                    child->pos.vx = rand() % 400 - 200;
                    child->pos.vy = rand() % 400 - 200;
                    child->scale = rand() % 96 + 32;
                }
            } else {
                slot->state = EFFECT_DONE;
            }
        }
        slot->frame++;
    }
}

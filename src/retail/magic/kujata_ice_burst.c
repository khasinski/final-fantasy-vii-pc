//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// The flash of light in the middle of the ice.
void MagicDrawIceBurst(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s16 scale;
    s16 fade;
    s32 t;

    if (frame < 5) {
        t = (frame << 12) / 5;
        scale = 0x800 + ((t * 0x5800) >> 12);
        fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            t = (frame << 12) / 5;
            fade = t;
            scale = 0x6000;
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }

    SetFarColor(0, 0, 0);
    g_MagicIceBurstModel.color = fade;
    MagicSetSpriteMatrix(&slot->pos, scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicIceBurstModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);

    if (!g_BattlePaused) {
        slot->frame++;
    }
}

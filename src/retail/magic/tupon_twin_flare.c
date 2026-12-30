//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponEffect g_BattleEffectSlots[];

// Two flares that grow for 3 frames, then shrink and fade for 12. The second one stands where the velocity says.
void MagicDrawTwinFlare(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    s32 scale;

    if (frame < 3) {
        t = (frame << 12) / 3;
        g_MagicFlareModel.color = 0;
        scale = (t * 0x800) >> 12;
    } else {
        frame -= 3;
        if (frame < 12) {
            t = (frame << 12) / 12;
            scale = ((FP12_ONE - t) * 0x800) >> 12;
            g_MagicFlareModel.color = t;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    MagicSetSpriteMatrix(&effect->pos, scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlareModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    MagicSetSpriteMatrix(&effect->velocity, scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlareModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

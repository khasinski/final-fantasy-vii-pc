//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern ModelRenderDesc g_MagicArthurFlash;
extern MATRIX g_MagicArthurFlashScale; // with the place in front of the camera

// The flash at the blow of King Arthur: an upright blade of light, point down, that grows, stays and
// then widens over the whole screen.
void MagicDrawArthurFlash(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 4) {
        t = (frame << 12) / 4;
        g_MagicArthurFlashScale.m[0][0] = g_MagicArthurFlashScale.m[1][1] = g_MagicArthurFlashScale.m[2][2] =
            LERP(0, 0x200, t);
    } else if ((frame -= 4) < 4) {
        g_MagicArthurFlashScale.m[0][0] = g_MagicArthurFlashScale.m[1][1] = g_MagicArthurFlashScale.m[2][2] = 0x200;
    } else if ((frame -= 4) < 15) {
        t = MagicEaseCamera((frame << 12) / 15, 0x3FF);
        g_MagicArthurFlashScale.m[0][0] = LERP(0x200, 0x1800, t);
        g_MagicArthurFlashScale.m[1][1] = g_MagicArthurFlashScale.m[2][2] = 0x200;
        if (frame == 11) {
            BattleScreenFlashIn(4);
        }
    } else {
        BattleScreenFlashOut(5);
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicArthurFlashScale);
    SetTransMatrix(&g_MagicArthurFlashScale);
    g_BattlePrim = BattleModelAddPrims(&g_MagicArthurFlash, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

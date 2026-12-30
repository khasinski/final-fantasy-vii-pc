//! PSYQ=3.3 CC1=2.6.3
#include "seija.h"

extern SpriteRenderDesc g_MagicFlash;
extern SpriteAnim* g_MagicFlashFrames[];

// Rises and fades. No part of the effect starts it.
void MagicDrawFlash(void) {
    MagicSwordEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_MagicFlash.frames = g_MagicFlashFrames[effect->kind];
    g_MagicFlash.color.r = g_MagicFlash.color.g = g_MagicFlash.color.b = 128 - effect->frame * 12;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy -= 400;
        if (++effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

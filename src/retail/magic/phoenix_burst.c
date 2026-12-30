//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "effect_prims.h"
#include "phoenix_work.h"

extern SpriteRenderDesc g_MagicBurstSprite;

// All the sparks of the explosion.
void MagicDrawBurst(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 scale;
    s32 i;

    frame = effect->frame;
    if (frame < 5) {
        PRIM_WORD(g_MagicBurstSprite.color) = FT4_GREY_TRANS;
        scale = frame * 0x1000 / 5;
    } else if ((frame -= 5) < 20) {
        PRIM_WORD(g_MagicBurstSprite.color) = FT4_GREY_TRANS;
        scale = 0x1000;
    } else {
        frame -= 20;
        if (frame >= 5) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        scale = 0x1000;
        g_MagicBurstSprite.color.r = g_MagicBurstSprite.color.g = g_MagicBurstSprite.color.b =
            (-((frame * 0x1000 / 5) * 128) >> 12) + 128;
    }
    for (i = 0; i < BURST_SPARKS; i++) {
        MagicSetSpriteMatrix(&g_MagicBurst[i].pos, scale * g_MagicBurst[i].scale >> 12, 0);
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurstSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            g_MagicBurst[i].pos.vx += g_MagicBurst[i].velocity.vx;
            g_MagicBurst[i].pos.vy += g_MagicBurst[i].velocity.vy;
            g_MagicBurst[i].pos.vz += g_MagicBurst[i].velocity.vz;
            g_MagicBurst[i].velocity.vx = g_MagicBurst[i].velocity.vx * 15 >> 4;
            g_MagicBurst[i].velocity.vy = g_MagicBurst[i].velocity.vy * 15 >> 4;
            g_MagicBurst[i].velocity.vz = g_MagicBurst[i].velocity.vz * 15 >> 4;
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

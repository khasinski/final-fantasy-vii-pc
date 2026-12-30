//! PSYQ=3.3 CC1=2.6.3
// A part of bio.c, biora.c, bioga1.c and bioga2.c.
#include "bio.h"
#include "effect_prims.h"

#ifndef SLIME_FADE_FRAMES
#define SLIME_FADE_FRAMES 10
#endif
#ifndef SLIME_LEVEL
#define SLIME_LEVEL 0x80 // biora and bioga2 have -0x80, which is the same in a byte
#endif

// Rises all the time: for ten frames as it is, then while it fades.
void MagicDrawSlime(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 10) {
        PRIM_WORD(g_MagicSlime.color) = FT4_GREY;
    } else if ((frame -= 10) < SLIME_FADE_FRAMES) {
        g_MagicSlime.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
        g_MagicSlime.color.r = g_MagicSlime.color.g = g_MagicSlime.color.b =
            -(frame * 0x80) / SLIME_FADE_FRAMES + SLIME_LEVEL;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicSlime.frameIndex = effect->frame % 7;
    BattleSetBillboardMatrix(&effect->pos, effect->size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSlime, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vy -= effect->speed;
    }
}

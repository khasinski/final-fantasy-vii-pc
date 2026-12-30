//! PSYQ=3.3 CC1=2.6.3
#include "nanntoka.h"

#define BAND_LINES 170

// Covers the screen with a picture for ten frames, seven of its lines for every ten of the screen. Not used, and most
// of its pictures and their palette are not in g_MagicTexture.
void MagicDrawBand(void) {
    MagicSceneEffect* effect = &CURRENT_EFFECT->scene;
    POLY_FT4* prim = g_MagicPrimBuffer;
    u32 left;
    u32 right;
    s32 start;
    s32 end;
    s32 row;
    s32 i;

    left = g_MagicBandTextures[effect->frame].left;
    right = g_MagicBandTextures[effect->frame].right;
    start = 0;
    end = VIEW_WIDTH;
    for (i = 0; i < BAND_LINES; i++) {
        row = i * 7 / 10 << 8;
        PRIM_WORD(prim->x0) = start;
        PRIM_WORD(prim->x1) = end;
        PRIM_WORD(prim->x2) = start + (2 << 16);
        PRIM_WORD(prim->x3) = end + (2 << 16);
        PRIM_WORD(prim->u0) = left + row;
        PRIM_WORD(prim->u1) = right + row;
        PRIM_WORD(prim->u2) = left + row + 0x10000;
        PRIM_WORD(prim->u3) = right + row + 0x10000;
        PRIM_WORD(prim->r0) = 0x606060;
        setlen(prim, 9);
        setcode(prim, PRIM_POLY_FT4 | PRIM_TRANS);
        start += 1 << 16;
        end += 1 << 16;
        addPrim(&g_CurrentDb->ot[4], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= 9) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

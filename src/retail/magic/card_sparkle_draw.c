//! PSYQ=3.3 CC1=2.6.3
#include "card_sparkle.h"
#include "effect_prims.h"

extern u8 g_MagicSparkleColumns[];

// A sparkle runs through the eight pictures of its row and ends with the first again, but not in the row at 0x80.
void MagicDrawSparkle(void) {
    MagicSparkleEffect* effect = CURRENT_EFFECT;
    s32 frame;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -500);
    SCRATCH_SPRITE->x = SCRATCH_SPRITE->y = -16;
    SCRATCH_SPRITE->u = g_MagicSparkleColumns[effect->frame];
    SCRATCH_SPRITE->v = effect->row;
    SCRATCH_SPRITE->w = 31;
    SCRATCH_SPRITE->h = 31;
    SCRATCH_SPRITE->tpage = effect->tpage;
    PRIM_WORD(SCRATCH_SPRITE->r) = FT4_GREY_TRANS;
    SCRATCH_SPRITE->clut = effect->clut;
    g_MagicPrimBuffer = BattleEffectSpriteAdd(SCRATCH_SPRITE, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        frame = ++effect->frame;
        if (effect->row == 0x80 ? frame >= 8 : frame >= 9) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

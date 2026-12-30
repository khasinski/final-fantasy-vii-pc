//! PSYQ=3.3 CC1=2.6.3
#include "sprite_tile.h"
#include "effect_prims.h"

// Adds a sprite and its texture page, which a SPRT does not hold: the mode comes later into the list, so it is drawn
// first.
void* MagicAddSpriteTile(MagicTileDesc* desc, OT_TYPE* ot, SPRT* prim) {
    DR_MODE* drMode;

    setlen(prim, 4);
    PRIM_WORD(prim->r0) = PRIM_WORD(desc->color);
    PRIM_WORD(prim->x0) = PRIM_WORD(desc->x);
    prim->u0 = desc->u;
    prim->v0 = desc->v;
    prim->clut = desc->clut;
    PRIM_WORD(prim->w) = desc->wh;
    AddPrim(ot, prim);
    drMode = (DR_MODE*)(prim + 1);
    SetDrawMode(drMode, 0, 1, desc->tpage, NULL);
    AddPrim(ot, drMode);
    return drMode + 1;
}

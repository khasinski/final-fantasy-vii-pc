//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect hikari2. hikari3 has the same.
#include "../magic/effect_data.h"

#ifndef NAME // hikari3 has names of its own
#define NAME(name) g_Hikari2##name
#endif

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicImpactExactFrameCount is its number of frames.
SPRITE_ANIM(6) NAME(ImpactExactAnim) = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};

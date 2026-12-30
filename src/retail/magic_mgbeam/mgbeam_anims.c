//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect mgbeam, between its pictures and models.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

// g_MagicPuffFrameCount is its number of frames.
SPRITE_ANIM(8) g_MgbeamPuffAnim = {
    SPRITE_ANIM_MARK, 8, {
#ifdef RETAIL_JP
        SPRITE_ROW_32(SPRITE_TRANS, 4, TEXTURE_PAGE, PALETTE(0)),
#else
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 128, TEXTURE_PAGE, PALETTE(0)),
#endif
    },
};

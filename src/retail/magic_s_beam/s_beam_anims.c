//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect s_beam.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(2) g_SBeamReticleAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_FRAME(0, -32, -32, 128, 64, TEXTURE_PAGE, PALETTE(1), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 192, 64, TEXTURE_PAGE, PALETTE(1), 64, 63, 64, 63),
    },
};

// MagicDrawBeamDebris never sets a frame, so only the first of the three pieces is seen.
SPRITE_ANIM(3) g_SBeamDebrisAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_FRAME(0, -16, -16, 0, 128, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -12, -12, 32, 128, TEXTURE_PAGE, PALETTE(0), 24, 24, 24, 24),
        SPRITE_FRAME(0, -8, -8, 56, 128, TEXTURE_PAGE, PALETTE(0), 16, 15, 16, 16),
    },
};

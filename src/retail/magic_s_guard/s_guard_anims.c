//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect s_guard.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM(1) g_SGuardParticleAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -24, -24, 1, 1, TEXTURE_PAGE, PALETTE(0), 48, 46, 48, 46),
    },
};

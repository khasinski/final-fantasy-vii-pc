//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect onsen. magma and magma2 have the same.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

static SPRITE_ANIM(1) s_ParticleAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
    },
};

SpriteRenderDesc g_MagicParticle = {(SpriteAnim*)&s_ParticleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicFlashLevel = 0;

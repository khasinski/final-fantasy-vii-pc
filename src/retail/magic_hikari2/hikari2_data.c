//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect hikari2, after its pictures and models. hikari3 has the same.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#ifndef NAME // hikari3 has names of its own
#define NAME(name) g_Hikari2##name
#endif

#define TEXTURE_PAGE PAGE(1, 832, 0)

extern SpriteAnim NAME(ImpactExactAnim);

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(0)),
    },
};

s16 g_MagicFadeLevel = 0;
s16 g_MagicFadeStep = 0;
SpriteRenderDesc g_MagicImpactExact = {&NAME(ImpactExactAnim), {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {64, 64, 64, SPRITE_POLY}};

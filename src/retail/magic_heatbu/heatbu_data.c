//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect heatbu, after its pictures and models.
#include "../magic/effect_data.h"

static SPRITE_ANIM_OF(1, 16) s_FlameAnim = {
#include "../magic/anim_picture_256.h"
};

SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_FlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

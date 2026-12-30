//! PSYQ=3.3 CC1=2.6.3
// The animations and descriptors of the effect magikal, after its pictures.
#include "../magic/effect_data.h"

static SPRITE_ANIM_OF(1, 16) s_BallAnim = {
#include "../magic/anim_picture_256.h"
};

SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_BallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

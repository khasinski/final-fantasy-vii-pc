//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect smkball.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

PuffAnim g_MagicPuffFrames = PUFF_ANIM(0, TEXTURE_PAGE, PALETTE(0));

MATRIX g_MagicScreenMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&g_MagicPuffFrames, {128, 128, 128, SPRITE_POLY_TRANS}};

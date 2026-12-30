//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect daisenp, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(2, 768, 0)

static PuffAnim s_PuffAnim = PUFF_ANIM(SPRITE_TRANS, TEXTURE_PAGE, PALETTE(0));

SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {36, 36, 36, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDustSprite = {(SpriteAnim*)&s_PuffAnim, {64, 64, 64, SPRITE_POLY_TRANS}};

//! PSYQ=3.3 CC1=2.6.3
// The animations and descriptors of the effect kusai, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(2, 768, 0)

static PuffAnim s_PuffAnim = PUFF_ANIM(SPRITE_TRANS, TEXTURE_PAGE, PALETTE(0));

SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {32, 32, 32, SPRITE_POLY_TRANS}};

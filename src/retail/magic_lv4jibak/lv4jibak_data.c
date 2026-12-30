//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect lv4jibak, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

static PuffAnim s_PuffAnim = PUFF_ANIM(SPRITE_TRANS, TEXTURE_PAGE, PALETTE(0));

VECTOR g_MagicForward = {0, 0, -0x1000};
// not used
VECTOR g_MagicUnusedUp = {0, -0x1000, 0};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

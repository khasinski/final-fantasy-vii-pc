//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect hatena.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

PuffAnim g_HatenaDustAnim = PUFF_ANIM(SPRITE_TRANS, TEXTURE_PAGE, PALETTE(0));

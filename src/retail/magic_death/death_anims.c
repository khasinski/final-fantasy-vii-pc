//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect death.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

#define TEXTURE_PAGE PAGE(2, 832, 0)

PuffAnimFull g_DeathPuffAnim = PUFF_ANIM_FULL(SPRITE_TRANS, TEXTURE_PAGE, PALETTE(0));

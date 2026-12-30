//! PSYQ=3.3 CC1=2.6.3
// Animations and descriptors of the effect tsurara.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 832, 0)

SPRITE_ANIM(16) g_MagicDriftFrames = {
#include "../magic/anim_impact_exact_16.h"
};

static SPRITE_ANIM(1) s_FlakeAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
    },
};

static SPRITE_ANIM(1) s_FlakeAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -16, 48, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
    },
};

SpriteRenderDesc g_MagicFlake = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicFlakeFrames[2] = {(SpriteAnim*)&s_FlakeAnim0, (SpriteAnim*)&s_FlakeAnim1};
SpriteRenderDesc g_MagicDrift = {(SpriteAnim*)&g_MagicDriftFrames, {128, 128, 128, SPRITE_POLY}};
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedDriftWord = 0;

//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect ito, after its pictures and animations.
#include "../magic/effect_data.h"
#include "../magic/ito.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

extern SpriteAnim g_ItoWebAnim0;
extern SpriteAnim g_ItoWebAnim1;
extern SpriteAnim g_ItoWebAnim2;

// g_MagicSpitFrameCount is its number of frames.
static SPRITE_ANIM(2) s_SpitAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 0, TEXTURE_PAGE, PALETTE(0)),
    },
};

s16 g_MagicTurn = 1;
SpriteRenderDesc g_MagicSpit = {(SpriteAnim*)&s_SpitAnim, {96, 96, 96, SPRITE_POLY}};
SpriteRenderDesc g_MagicWeb = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicWebFrames[3] = {&g_ItoWebAnim0, &g_ItoWebAnim1, &g_ItoWebAnim2};

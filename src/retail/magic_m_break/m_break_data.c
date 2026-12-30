//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect m_break, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

extern s32 g_MBreakBallModel[];

static SPRITE_ANIM(4) s_SparkAnim = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(0, -32, -32, 128, 32, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(0, -24, -24, 192, 0, TEXTURE_PAGE, PALETTE(0), 48, 47, 56, 56),
        SPRITE_CELL(32, 0, 5, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -8, -8, 136, 8, TEXTURE_PAGE, PALETTE(0), 16, 16, 16, 16),
    },
};

MATRIX g_MagicBallMatrix = {IDENTITY_ROTATION, {0, 0, -180}};
ModelRenderDesc g_MagicBall = {g_MBreakBallModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBallRotation = {0, 0, 0};
SVECTOR g_MagicHaloRotation = {0, 0, 0};
// not used: the vertex pool of the ball
s32* g_MagicUnusedModel = &g_MBreakBallModel[1];
VECTOR g_MagicHaloScale = {0x1200, 0x1200, 0x1200};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBurst = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

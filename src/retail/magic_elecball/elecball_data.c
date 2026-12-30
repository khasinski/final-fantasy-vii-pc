//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect elecball, after its pictures.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"
#include "../magic/lightning_anim.h"

static SPRITE_ANIM(5) s_BallAnim = {
    SPRITE_ANIM_MARK, 5, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 64, 0, PAGE(1, 960, 0), PALETTE(2), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 120, 0, PAGE(1, 960, 0), PALETTE(2), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -16, -16, 168, 8, PAGE(1, 960, 0), PALETTE(2), 32, 32, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -16, -16, 200, 8, PAGE(1, 960, 0), PALETTE(2), 32, 32, 32, 32),
    },
};

static SPRITE_ANIM(12) s_LightningAnim = LIGHTNING_ANIM(SPRITE_CELL);

SpriteRenderDesc g_MagicBall = {(SpriteAnim*)&s_BallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
BattleSpriteDesc g_MagicBallGlow = {
    -64, -64, 0, 64, 127, 127, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 960, 0), PALETTE(1),
};
BattleSpriteDesc g_MagicBallRing = {
    -16, -16, 128, 64, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 960, 0), PALETTE(3),
};
SpriteRenderDesc g_MagicBallLightning = {(SpriteAnim*)&s_LightningAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicCharge = {(SpriteAnim*)&s_LightningAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

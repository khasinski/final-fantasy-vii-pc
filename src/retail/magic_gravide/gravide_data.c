//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect gravide, after its pictures.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"
#include "../magic/lightning_anim.h"

static SPRITE_ANIM(5) s_OrbAnim = {
    SPRITE_ANIM_MARK, 5, {
        SPRITE_PLAIN_CELL(64, SPRITE_TRANS, 0, 0, PAGE(2, 960, 0), PALETTE(2)),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -24, -24, 64, 0, PAGE(2, 960, 0), PALETTE(2), 48, 48),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -24, -24, 120, 0, PAGE(2, 960, 0), PALETTE(2), 48, 48),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -16, -16, 168, 8, PAGE(2, 960, 0), PALETTE(2), 32, 32),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -16, -16, 200, 8, PAGE(2, 960, 0), PALETTE(2), 32, 32),
    },
};

static SPRITE_ANIM(2) s_SphereAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -56, -56, 0, 64, PAGE(2, 960, 0), PALETTE(1), 112, 112),
        SPRITE_PLAIN_FRAME(SPRITE_TRANS, -56, -56, 112, 64, PAGE(2, 960, 0), PALETTE(1), 112, 112),
    },
};

static SPRITE_ANIM(12) s_LightningAnim = LIGHTNING_ANIM(SPRITE_PLAIN_CELL);

SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSphere = {(SpriteAnim*)&s_SphereAnim, {128, 128, 128, SPRITE_POLY}, 1, 0};
SpriteRenderDesc g_MagicLightning = {(SpriteAnim*)&s_LightningAnim, {128, 128, 128, SPRITE_POLY}};

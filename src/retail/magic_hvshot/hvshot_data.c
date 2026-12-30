//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hvshot, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_HvshotChargeModel[];

MATRIX g_MagicChargeMatrix = {IDENTITY_ROTATION, {0, 0, -180}};
ModelRenderDesc g_MagicCharge = {g_HvshotChargeModel, 0, 0, 128, TPAGE(0, 0, 0, 0), 0};
SVECTOR g_MagicChargeRotation1 = {0, 0, 0};
SVECTOR g_MagicChargeRotation2 = {0, 0, 0};
// not used
s32* g_MagicUnusedModel = &g_HvshotChargeModel[1];
VECTOR g_MagicChargeScale = {0x1200, 0x1200, 0x1200};
#define TEXTURE_PAGE PAGE(1, 768, 0)

BattleSpriteDesc g_MagicSparks[3] = {
    {-16, -16, 128, 0, 32, 32, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
    {-12, -12, 128, 32, 24, 24, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
    {-8, -8, 128, 56, 16, 16, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
};
BattleSpriteDesc g_MagicDebris[3] = {
    {-16, -16, 160, 0, 32, 32, 128, 128, 128, SPRITE_POLY, TEXTURE_PAGE, PALETTE(1)},
    {-12, -12, 152, 32, 24, 24, 128, 128, 128, SPRITE_POLY, TEXTURE_PAGE, PALETTE(1)},
    {-8, -8, 144, 56, 16, 16, 128, 128, 128, SPRITE_POLY, TEXTURE_PAGE, PALETTE(1)},
};
BattleSpriteDesc g_MagicHitSparks[3] = {
    {-16, -16, 128, 0, 32, 32, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
    {-12, -12, 128, 32, 24, 24, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
    {-8, -8, 128, 56, 16, 16, 128, 128, 128, SPRITE_POLY_TRANS, TEXTURE_PAGE, PALETTE(0)},
};

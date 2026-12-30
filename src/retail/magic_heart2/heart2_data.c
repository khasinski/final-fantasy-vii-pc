//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect heart2, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_Heart2GroundAnim;
extern SpriteAnim g_Heart2GroundGlowAnim;
extern s32 g_Heart2PillarModel[];

VECTOR g_MagicCardForward = {0, 0, -0x1000};
VECTOR g_MagicCardAxis = {0x1000, 0, 0};
SpriteRenderDesc g_MagicGround = {&g_Heart2GroundAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicGroundGlow = {&g_Heart2GroundGlowAnim, {128, 128, 128, SPRITE_POLY}};
MATRIX g_MagicGroundMatrix = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
RECT g_MagicPaletteRect = {128, PALETTE_ROW, 16, 1};
BattleSpriteDesc g_MagicSparkle = {
    -16, -16, 128, 0, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 832, 0), PALETTE(2),
};
SVECTOR g_MagicPillarRotation = {0, 0, 0};
VECTOR g_MagicPillarSize = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicPillar = {g_Heart2PillarModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};

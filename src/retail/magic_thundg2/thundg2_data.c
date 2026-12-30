//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect thundg2.
#include "../magic/effect_data.h"
#include "../magic/bolt.h"

extern s32 g_Thundg2RockModel[];
extern SpriteAnim g_Thundg2BoltSparkAnim;
extern s32 g_Thundg2BoltGroundModel[];

MATRIX g_MagicBoltMatrix = {{{0x2500, 0, 0}, {0, 0x2500, 0}, {0, 0, 0x2500}}, {0, 0, 0}};
ModelRenderDesc g_MagicRock = {g_Thundg2RockModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicRockShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicShadowMatrix = {{{0x400, 0, 0}, {0, 0x400, 0}, {0, 0, 0x400}}, {0, 0, 0}};
SpriteRenderDesc g_MagicScreenBolt = {&g_MagicScreenBoltFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicScreenBoltMatrix = {{{0x1800, 0, 0}, {0, 0x1400, 0}, {0, 0, 0x1000}}, {0, -296, 0}};
SpriteRenderDesc g_MagicBoltSpark = {&g_Thundg2BoltSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicBoltGround = {g_Thundg2BoltGroundModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicBoltGroundMatrix = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};

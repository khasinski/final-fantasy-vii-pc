//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect spark.
#include "../magic/effect_data.h"

extern SpriteAnim g_SparkBeamStartAnim;
extern SpriteAnim g_SparkBeamEndAnim;
extern SpriteAnim g_SparkArcAnim;
extern SpriteAnim g_SparkBurstAnim;

VECTOR g_MagicBeamFront = {0, 0, -0x1000};
VECTOR g_MagicBeamFace = {0, -0x1000, 0};
// not used
VECTOR g_MagicUnusedAxis = {0x1000, 0, 0};
s32 g_MagicFlashScales[5] = {0x200, 0x500, 0x1000, 0x400, 0x100};
SpriteRenderDesc g_MagicBeamStart = {&g_SparkBeamStartAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBeamEnd = {&g_SparkBeamEndAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicArcSprite = {&g_SparkArcAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBurstSprite = {&g_SparkBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

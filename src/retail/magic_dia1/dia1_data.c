//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect dia1, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_Dia1SparkleAnim;
extern SpriteAnim g_Dia1BurstAnim;

VECTOR g_MagicCardForward = {0, 0, -0x1000};
VECTOR g_MagicCardAxis = {0x1000, 0, 0};
SpriteRenderDesc g_MagicSparkle = {&g_Dia1SparkleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBurst = {&g_Dia1BurstAnim, {104, 104, 104, SPRITE_POLY_TRANS}};

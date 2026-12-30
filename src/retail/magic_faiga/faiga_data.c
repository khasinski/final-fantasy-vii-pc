//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect faiga, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_FaigaBallAnim;
extern SpriteAnim g_FaigaSparkAnim;

SpriteRenderDesc g_MagicBall = {&g_FaigaBallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlame = {&g_FaigaSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

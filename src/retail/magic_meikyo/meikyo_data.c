//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect meikyo, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_MeikyoBallAnim;

SpriteRenderDesc g_MagicBall = {&g_MeikyoBallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicWater = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};

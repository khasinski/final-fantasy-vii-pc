//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect conf, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_ConfDustAnim;
extern SpriteAnim g_ConfStarAnim;

VECTOR g_MagicForward = {0, 0, -0x1000};
VECTOR g_MagicDollFront = {0, 0, -0x1000};
SpriteRenderDesc g_MagicDust = {&g_ConfDustAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicStar = {&g_ConfStarAnim, {104, 104, 104, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicOrbitStar = {&g_ConfStarAnim, {104, 104, 104, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFallingStar = {&g_ConfStarAnim, {104, 104, 104, SPRITE_POLY_TRANS}};

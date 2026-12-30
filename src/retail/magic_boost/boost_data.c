//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect boost, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/boost.h"

extern SpriteAnim g_BoostBattleImpactAnim;

SpriteRenderDesc g_MagicBattleImpact = {&g_BoostBattleImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDust = {&g_MagicDustFrames, {128, 128, 128, SPRITE_POLY_TRANS}};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect chi, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/chi.h"

extern SpriteAnim g_ChiBattleImpactAnim;

SpriteRenderDesc g_MagicBattleImpact = {&g_ChiBattleImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicRoundFrames[ROUND_COUNT + 2] = {20, 24, 31, 39, 47, 57, 64, 80, 88, 96, 113, 0};
s16 g_MagicHitFrames[ROUND_COUNT] = {22, 27, 36, 43, 54, 60, 71, 85, 93, 105};

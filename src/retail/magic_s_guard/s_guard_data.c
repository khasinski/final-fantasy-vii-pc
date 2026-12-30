//! PSYQ=3.3 CC1=2.6.3
// Descriptors of the effect s_guard.
#include "../magic/effect_data.h"

extern SpriteAnim g_SGuardParticleAnim;

SpriteRenderDesc g_MagicParticleSprite = {&g_SGuardParticleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicStar = {&g_SGuardParticleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

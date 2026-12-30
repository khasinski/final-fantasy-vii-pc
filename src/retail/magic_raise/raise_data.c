//! PSYQ=3.3 CC1=2.6.3
// Descriptors of the effect raise.
#include "../magic/effect_data.h"
#include "../magic/raise.h"

extern SpriteAnim g_RaiseLightAnim;

BattleSpriteDesc g_MagicSmoke = {
    -16, -16, 0, 64, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 483),
};
BattleSpriteDesc g_MagicVapour = {
    -16, -16, 0, 64, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 483),
};
SpriteRenderDesc g_MagicLight = {&g_RaiseLightAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

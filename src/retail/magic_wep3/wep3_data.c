//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect wep3.
#include "../magic/effect_data.h"

extern SpriteAnim g_Wep3BlastAnim;
extern SpriteAnim g_Wep3OrbAnim;
extern SpriteAnim g_Wep3RayAnim;
extern SpriteAnim g_Wep3BallAnim;

VECTOR g_MagicForward = {0, 0, -0x1000};
VECTOR g_MagicDown = {0, 0x1000, 0};
SpriteRenderDesc g_MagicBlast = {&g_Wep3BlastAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicOrb = {&g_Wep3OrbAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicRay = {&g_Wep3RayAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSpark = {&g_Wep3BallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

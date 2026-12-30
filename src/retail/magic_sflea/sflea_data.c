//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect sflea.
#include "../magic/effect_data.h"

extern SpriteAnim g_SfleaBurstAnim;
extern SpriteAnim g_SfleaFlareGlowAnim;
extern SpriteAnim g_SfleaGlintAnim;

s16 g_MagicGlintFrames[12] = {7, 5, 3, 1, 0, 0, 1, 2, 3, 4, 6, 7};
SpriteRenderDesc g_MagicBurst = {&g_SfleaBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// Only for MagicDrawFlareGlow of flare_sparks.c, which nothing in this effect starts.
SpriteRenderDesc g_MagicFlareGlow = {&g_SfleaFlareGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicGlint = {&g_SfleaGlintAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSpark = {&g_SfleaGlintAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// The places of the sparks around the target. The effect gets as far as FLARE_BURST_COUNT (44) of them.
s16 g_MagicSparkPitch[48] = {
    0, -800, -420, 200, -550, 310, 540, -190, -650, 40, -140, 230, -240, 350, -430, 630, -210, -720, 190, 450, -310,
    620, -390, 230, -260, 520, -610, 390, -730, 510, -490, 360, 40, 125, -225, 325, -455, -825, 15, 300, -515, -325, 85,
    -675, 410, -755, -495, 175,
};
s16 g_MagicSparkYaw[48] = {
    0, 1500, 3000, 500, 1000, 1900, 4000, 3300, 3100, 1300, 440, 2100, 2810, 600, 100, 2300, 2700, 230, 2000, 1200,
    3800, 800, 2500, 150, 300, 1100, 3130, 2600, 900, 1450, 1650, 2400, 1650, 390, 3250, 2150, 880, 2950, 1300, 20,
    1950, 2360, 3950, 550, 1850, 3550, 2730, 850,
};

//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect seija.
#include "../magic/effect_data.h"
#include "../magic/seija.h"

extern SpriteAnim g_SeijaFlashAnim0;
extern SpriteAnim g_SeijaFlashAnim1;
extern SpriteAnim g_SeijaFlashAnim2;
extern SpriteAnim g_SeijaFlashAnim3;
extern SpriteAnim g_SeijaSequenceAnim0;
extern SpriteAnim g_SeijaSequenceAnim1;
extern SpriteAnim g_SeijaSequenceAnim2;
extern SpriteAnim g_SeijaSparkAnim;

SpriteRenderDesc g_MagicFlash = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicFlashFrames[4] = {&g_SeijaFlashAnim0, &g_SeijaFlashAnim1, &g_SeijaFlashAnim2, &g_SeijaFlashAnim3};
SpriteRenderDesc g_MagicSequence = {&g_SeijaSequenceAnim0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicAnimations[3] = {&g_SeijaSequenceAnim0, &g_SeijaSequenceAnim1, &g_SeijaSequenceAnim2};
SpriteRenderDesc g_MagicSpark = {&g_SeijaSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicPillar = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicPillarRotation = {0, 0, 0};
// The last one is no jump: it ends the trail of the one before.
s16 g_MagicJumpFrames[HIT_COUNT + 1] = {20, 24, 31, 39, 47, 57, 64, 80, 88, 96, 113, 120, 136, 144, 152, 169};
s16 g_MagicHitFrames[HIT_COUNT] = {22, 27, 36, 43, 54, 60, 71, 85, 93, 105, 116, 127, 141, 149, 161};
s16 g_MagicHit = 0;
s16 g_MagicHitDelay = 0;

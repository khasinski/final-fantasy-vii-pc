//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect beat, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/work_types.h"

typedef struct MagicSparkWork MagicSparkWork; // of beat.c

extern s32 g_BeatPillarModel[];
extern SpriteAnim g_BeatSparkAnim;
extern SpriteAnim g_BeatGlintAnim;

ModelRenderDesc g_MagicPillar = {
    g_BeatPillarModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicSpark = {&g_BeatSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
MagicSparkWork* g_MagicSparkWork = (MagicSparkWork*)getScratchAddr(0);
SpriteRenderDesc g_MagicGlint = {&g_BeatGlintAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBurst = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
VectorWork* g_MagicGlintWork = (VectorWork*)getScratchAddr(0);

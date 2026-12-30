//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect alex, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/alex.h"

typedef struct AlexCrackWork AlexCrackWork; // of alex_rubble.c
typedef struct AlexSpikeWork AlexSpikeWork; // of alex_blast.c

extern s32 g_AlexSpikeModel[];
extern s32 g_AlexPillarModel[];
extern SpriteAnim g_AlexWhiteoutAnim0;
extern SpriteAnim g_AlexWhiteoutAnim1;
extern SpriteAnim g_AlexWhiteoutAnim2;
extern SpriteAnim g_AlexWhiteoutAnim3;
extern SpriteAnim g_AlexWhiteoutAnim4;
extern SpriteAnim g_AlexWhiteoutAnim5;
extern SpriteAnim g_AlexWhiteoutAnim6;
extern SpriteAnim g_AlexWhiteoutAnim7;
extern SpriteAnim g_AlexWhiteoutAnim8;
extern SpriteAnim g_AlexWhiteoutAnim9;
extern SpriteAnim g_AlexWhiteoutAnim10;
extern SpriteAnim g_AlexWhiteoutAnim11;

ModelRenderDesc g_MagicSpikeModel = {
    g_AlexSpikeModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
AlexSpikeWork* g_MagicSpikeWork = (AlexSpikeWork*)getScratchAddr(0);
ModelRenderDesc g_MagicPillarModel = {
    g_AlexPillarModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
MATRIX g_MagicPillarMatrix = {IDENTITY_ROTATION, {0, 0, ALEX_TARGET_Z}};
MATRIX* g_MagicPillarWork = (MATRIX*)getScratchAddr(0);
SpriteAnim* g_MagicWhiteoutFrames[WHITEOUT_FRAMES] = {
    &g_AlexWhiteoutAnim0,
    &g_AlexWhiteoutAnim1,
    &g_AlexWhiteoutAnim2,
    &g_AlexWhiteoutAnim3,
    &g_AlexWhiteoutAnim4,
    &g_AlexWhiteoutAnim5,
    &g_AlexWhiteoutAnim6,
    &g_AlexWhiteoutAnim7,
    &g_AlexWhiteoutAnim8,
    &g_AlexWhiteoutAnim9,
    &g_AlexWhiteoutAnim10,
    &g_AlexWhiteoutAnim11,
};
SpriteRenderDesc g_MagicWhiteout = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicWhiteoutMatrix = {{{0x2800, 0, 0}, {0, 0x2800, 0}, {0, 0, 0}}, {0, -296, 0x1000}};
ModelRenderDesc g_MagicRubbleModel = {0, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicRubbleModels[3] = {g_AlexDebrisModel1, g_AlexDebrisModel2, g_AlexDebrisModel3};
ModelWork* g_MagicRubbleWork = (ModelWork*)getScratchAddr(0);
AlexCrackWork* g_MagicCrackWork = (AlexCrackWork*)getScratchAddr(0);
SVECTOR g_MagicFootPos[2] = {{4000, 0, 3000}, {-4000, 0, 3000}};
SVECTOR* g_MagicCrackCenter = (SVECTOR*)getScratchAddr(0);

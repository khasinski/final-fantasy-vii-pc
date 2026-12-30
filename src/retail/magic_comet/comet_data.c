//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect comet, after its pictures and models. cometeo has the same.
#define PALETTE_ROW 484
#include "../magic/effect_data.h"

#ifndef MODEL // cometeo has models of its own
#define MODEL(name) g_Comet##name
#endif

#define TEXTURE_PAGE PAGE(1, 960, 0)

extern s32 MODEL(CometCoreModel)[];
extern s32 MODEL(CometTailModel)[];
extern s32 MODEL(CraterModel)[]; // g_MagicCraterDomeModel of the code
extern s32 MODEL(RockModel)[];   // g_MagicRockModel of the code

// g_MagicBurstFrameCount is its number of frames.
static SPRITE_ANIM(8) s_BurstAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 64, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};

ModelRenderDesc g_MagicCometCore = {MODEL(CometCoreModel), MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 0, 0, 0), 0};
ModelRenderDesc g_MagicCometTail = {
    MODEL(CometTailModel), MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicCometRotation = {0, 0, 0};
VECTOR g_MagicCometScale = {0xA00, 0xA00, 0xA00};
MATRIX g_MagicCometShadowMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicCometShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
ModelRenderDesc g_MagicCrater = {MODEL(CraterModel), MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicCraterMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicRock = {MODEL(RockModel), MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicRockShadowMatrix = {{{0x500, 0, 0}, {0, 0x500, 0}, {0, 0, 0x500}}, {0, 0, 0}};
ModelRenderDesc g_MagicRockShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
SpriteRenderDesc g_MagicBurst = {(SpriteAnim*)&s_BurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect bioga1, after its pictures and models.
#define PALETTE_ROW 485
#include "../magic/effect_data.h"
#include "../magic/bioga1.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

extern s32 g_Bioga1BlobModel1[];
extern s32 g_Bioga1BlobModel2[];
extern s32 g_Bioga1BlobModel3[];
extern s32 g_Bioga1BlobModel4[];
extern s32 g_Bioga1BlobModel5[];
extern s32 g_Bioga1BlobModel6[];
extern s32 g_Bioga1BlobModel7[];
extern s32 g_Bioga1BlobModel8[];
extern s32 g_Bioga1SphereModel[];

static SPRITE_ANIM(7) s_SlimeAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 0, 4, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -16, -32, 48, 144, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_FRAME(0, -39, -64, 96, 128, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 64),
        SPRITE_FRAME(0, -40, -80, 176, 128, TEXTURE_PAGE, PALETTE(0), 80, 79, 64, 64),
        SPRITE_FRAME(0, -56, -96, 0, 192, TEXTURE_PAGE, PALETTE(0), 112, 112, 64, 63),
        SPRITE_FRAME(0, -32, -112, 112, 192, TEXTURE_PAGE, PALETTE(0), 64, 64, 48, 48),
        SPRITE_FRAME(0, -16, -112, 192, 208, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
    },
};

ModelRenderDesc g_MagicBlob = {0, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBlobModels[BLOB_COUNT] = {
    g_Bioga1BlobModel1, g_Bioga1BlobModel2, g_Bioga1BlobModel3, g_Bioga1BlobModel4,
};
s32* g_MagicBlobShapes[BLOB_COUNT] = {
    g_Bioga1BlobModel5, g_Bioga1BlobModel6, g_Bioga1BlobModel7, g_Bioga1BlobModel8,
};
MATRIX g_MagicBlobMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
ModelRenderDesc g_MagicSphere = {g_Bioga1SphereModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSphereMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
// not used: the place of a palette
RECT g_MagicUnusedClutArea = {128, 484, 16, 1};
SpriteRenderDesc g_MagicSlime = {(SpriteAnim*)&s_SlimeAnim, {128, 128, 128, SPRITE_POLY}};

//! PSYQ=3.3 CC1=2.6.3
// Tables of the effect gaisei between its code, pictures and models.
#include "../magic/effect_data.h"

ModelRenderDesc g_MagicStageModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicStageAngles = {0x400, 0, 0};
VECTOR g_MagicStageScale = {0xC00, 0x1000, 0x1000};
// Lies over the copy of the ground, all of it the one black texel of g_MagicPicture. It is added, so it leaves the
// colours alone, but sets the bit that makes the ground translucent as a texture.
POLY_FT4 g_MagicStageCover = {
    PRIM_LENGTH(9), 128, 128, 128, PRIM_POLY_FT4 | PRIM_TRANS, 0, 0, 63, 255, 0, 196, 0, 63, 255, TPAGE(2, 1, 768, 0),
    0, 256, 63, 255, 0, 196, 256, 63, 255, 0,
};

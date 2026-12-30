//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect gaishu, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/gaishu.h"

extern s32 g_GaishuCylinderModel[];
extern s32 g_GaishuRingModel[];

SVECTOR g_MagicDomeRotation = {0, 0, 0};
ModelRenderDesc g_MagicCylinder = {
    g_GaishuCylinderModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicCylinderLevel = 0;
s16 g_MagicDomeScale = 0x800;
SVECTOR g_MagicRingRotation = {0, 0, 0};
ModelRenderDesc g_MagicRing = {
    g_GaishuRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicRingLevel = 0;

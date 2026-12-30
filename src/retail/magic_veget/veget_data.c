//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect veget.
#include "../magic/effect_data.h"
#include "../magic/veget.h"

typedef struct MagicThrowPath MagicThrowPath;
typedef struct MagicThrowWork MagicThrowWork;

ModelRenderDesc g_MagicItem = {g_MagicItem0, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicShadow = {
    g_BattleShadowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 2, 0, 0), 0,
};
MATRIX g_MagicShadowMatrix = {{{0x400, 0, 0}, {0, 0x400, 0}, {0, 0, 0x400}}, {0, 0, 0}};
MagicThrowWork* g_MagicScratch = (MagicThrowWork*)getScratchAddr(0);
MagicThrowPath* g_MagicThrowPath = (MagicThrowPath*)getScratchAddr(0);

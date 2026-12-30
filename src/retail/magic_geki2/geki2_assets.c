//! PSYQ=3.3 CC1=2.6.3
// The pictures, models and animations of the effect geki2, extracted from the disc.
#include <libgte.h>
#include "common.h"

#ifdef RETAIL_JP
u32 g_MagicTexture[32848]; // from the disc

s32 g_Geki2RingModel[125]; // from the disc

s32 g_Geki2DomeModel1[249]; // from the disc

s32 g_Geki2DomeModel2[249]; // from the disc

s32 g_Geki2DomeModel3[249]; // from the disc

s32 g_Geki2DomeModel4[249]; // from the disc

s32 g_Geki2TubeModel1[117]; // from the disc

s32 g_Geki2TubeModel2[117]; // from the disc

s32 g_Geki2TubeModel3[117]; // from the disc

s32 g_Geki2TubeModel4[117]; // from the disc

s32 g_Geki2SwirlModel1[] = {
#include "magic_geki2/g_Geki2SwirlModel1.inc"
};

s32 g_Geki2SwirlModel2[] = {
#include "magic_geki2/g_Geki2SwirlModel2.inc"
};

s32 g_Geki2SwirlModel3[] = {
#include "magic_geki2/g_Geki2SwirlModel3.inc"
};

s32 g_Geki2SwirlModel4[] = {
#include "magic_geki2/g_Geki2SwirlModel4.inc"
};

s32 g_Geki2ShockwaveModel[] = {
#include "magic_geki2/g_Geki2ShockwaveModel.inc"
};

s32 g_Geki2FocusModel[] = {
#include "magic_geki2/g_Geki2FocusModel.inc"
};
#else
u32 g_MagicTexture[32848]; // from the disc

s32 g_Geki2UnusedCylinderModel[113]; // from the disc

s32 g_Geki2DomeModel1[249]; // from the disc

s32 g_Geki2DomeModel2[249]; // from the disc

s32 g_Geki2DomeModel3[249]; // from the disc

s32 g_Geki2DomeModel4[249]; // from the disc

s32 g_Geki2TubeModel1[117]; // from the disc

s32 g_Geki2TubeModel2[117]; // from the disc

s32 g_Geki2TubeModel3[117]; // from the disc

s32 g_Geki2TubeModel4[117]; // from the disc

s32 g_Geki2ColumnModel[117]; // from the disc

s32 g_Geki2RingModel[125]; // from the disc
#endif

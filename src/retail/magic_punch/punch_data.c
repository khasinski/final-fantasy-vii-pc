//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect punch.
#include "../magic/effect_data.h"

extern s32 g_PunchSpikedBallModel[];
extern s32 g_PunchSpikedBallModel2[];

s16 g_MagicBothFists = 0;
s16 g_MagicFlashLevel = 8;
SVECTOR g_MagicFistRotation = {0, 0x800, 0};
ModelRenderDesc g_MagicFist = {0, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicFistModels[2] = {g_PunchSpikedBallModel, g_PunchSpikedBallModel2};

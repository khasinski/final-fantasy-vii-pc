#include "chocobo_retail.h"

SVECTOR g_ChocoboEyeGoal = {0};
SVECTOR g_ChocoboTargetGoal = {0};
s32 g_ChocoboEventPending = 0;

ChocoboChaseCamera g_ChocoboChaseCameras[3] = {
    {-500, -500, 3},
    {250, 300, 3},
    {9500, 7500, 3},
};

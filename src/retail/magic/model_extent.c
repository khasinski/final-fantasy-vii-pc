//! PSYQ=3.3 CC1=2.6.3
#include "model_extent.h"

// The highest and lowest bones of a model.
void MagicGetModelExtent(s16 id, s16* top, s16* bottom) {
    SVECTOR pos;
    s32 highest = 0x7FFF;
    s32 lowest = -0x8000;
    s32 i;

    for (i = 0; i < g_BattleModels[id].numBones; i++) {
        BattleGetPartPosition(id, i, &pos);
        if (pos.vy < highest) {
            highest = pos.vy;
        }
        if (pos.vy > lowest) {
            lowest = pos.vy;
        }
    }
    *top = highest;
    *bottom = lowest;
}

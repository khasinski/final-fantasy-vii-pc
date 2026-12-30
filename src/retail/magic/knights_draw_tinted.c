//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

// Fades a model to a colour that itself fades to black.
void* MagicAddTintedModel(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, CVECTOR* tint, s32 fade) {
    CVECTOR far;

    SetFarColor(0, 0, 0);
    DpqColor(tint, fade, &far);
    desc->color += ((FP12_ONE - desc->color) * fade) >> 12;
    SetFarColor(far.r, far.g, far.b);
    return BattleModelAddPrims(desc, ot, shift, prim);
}

//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"

// For overlays that return a pointer, but have no data of their own.
void* MagicDispatch(s32 targetMask, s32 caster) {
    MagicStart(targetMask, caster);
    return NULL;
}

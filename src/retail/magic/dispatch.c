//! PSYQ=3.3 CC1=2.6.3

#include "dispatch.h"

// The entry point of an overlay, which the battle calls. Some overlays return a block of data of their own.
#ifdef MAGIC_RETURN_DATA
extern s32 g_MagicEntryData[];

void* MagicDispatch(s32 targetMask, s32 caster) {
    MagicStart(targetMask, caster);
    return g_MagicEntryData;
}
#else
void MagicDispatch(s32 targetMask, s32 caster) { MagicStart(targetMask, caster); }
#endif

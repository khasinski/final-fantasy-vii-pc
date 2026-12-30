//! PSYQ=3.3 CC1=2.6.3

#include "dispatch.c"

// The second entry point: a later step of the attack (garyu, hakou, sting) or another form of it (gesui).
#ifdef MAGIC_RETURN_DATA
void* MagicDispatchAlternate(s32 targetMask, s32 caster) {
    MagicStartAlternate(targetMask, caster);
    return g_MagicEntryData;
}
#else
void MagicDispatchAlternate(s32 targetMask, s32 caster) { MagicStartAlternate(targetMask, caster); }
#endif

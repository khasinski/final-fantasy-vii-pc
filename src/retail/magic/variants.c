//! PSYQ=3.3 CC1=2.6.3

#include <common.h>

void MagicStartVariant(s32 targetMask, s32 caster, s32 variant);

// The entry points of an overlay that has several attacks or forms of one.
#ifdef MAGIC_VARIANT_DATA
extern s32 g_MagicEntryData[];
#define VARIANT(id)                                                                                                    \
    void* MagicDispatchVariant##id(s32 targetMask, s32 caster) {                                                       \
        MagicStartVariant(targetMask, caster, id);                                                                     \
        return g_MagicEntryData;                                                                                       \
    }
VARIANT(0)
VARIANT(1)
#else
#define VARIANT(id)                                                                                                    \
    void MagicDispatchVariant##id(s32 targetMask, s32 caster) { MagicStartVariant(targetMask, caster, id); }

#ifndef MAGIC_COMBO
VARIANT(0)
#endif
VARIANT(1)
VARIANT(2)
VARIANT(3)
#ifdef MAGIC_COMBO
VARIANT(4)
VARIANT(5)
VARIANT(6)
VARIANT(7)
#endif
#endif

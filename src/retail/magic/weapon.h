#ifndef RETAIL_MAGIC_WEAPON_H
#define RETAIL_MAGIC_WEAPON_H

#include <common.h>

// The entry points of an overlay for the command Throw: one for each weapon of a character, in the order of the items
// and without those that cannot be thrown. Each chooses the model and one of the ways to throw the overlay has.
s32* g_MagicWeaponResource; // the model
s32 g_MagicWeaponVariant;
void MagicStart(s32 targetMask, s32 caster);

#define WEAPON_ENTRY(index, variant)                                                                                   \
    extern s32 g_MagicWeaponResource##index[];                                                                         \
    void MagicWeapon##index(s32 targetMask, s32 caster) {                                                              \
        g_MagicWeaponResource = g_MagicWeaponResource##index;                                                          \
        g_MagicWeaponVariant = (variant);                                                                              \
        MagicStart(targetMask, caster);                                                                                \
    }

#endif

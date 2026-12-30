#ifndef RETAIL_MAGIC_ATTACK_TARGET_H
#define RETAIL_MAGIC_ATTACK_TARGET_H

#include <common.h>

// Who attacks, and the first of the targets: MagicStart notes them for the tasks. Some overlays have an s16 for the
// caster; those declare it themselves.
s32 g_MagicCaster;
s32 g_MagicFirstTarget;
s32 g_MagicTargetMask; // a bit for each target

#endif

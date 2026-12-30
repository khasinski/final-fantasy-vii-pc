#ifndef RETAIL_MAGIC_LAUNCH_H
#define RETAIL_MAGIC_LAUNCH_H

#include <common.h>

// What MagicStart hands to MagicAnimationRegister: called for each target. An overlay with such an
// attack has one of the two, its own or that of a shared unit like follow.c, pair.c, path.c and endpoints.c.
void MagicAttachTarget(s32 target, s32 caster);
void MagicSpawnPath(s32 target, s32 caster);

#endif

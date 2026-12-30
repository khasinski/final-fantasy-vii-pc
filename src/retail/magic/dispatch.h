#ifndef MAGIC_DISPATCH_H
#define MAGIC_DISPATCH_H

#include <common.h>

// The dispatcher passes both arguments even to effects with no caster or no targets.
void MagicStart(s32 targetMask, s32 caster);
void MagicStartAlternate(s32 targetMask, s32 caster);

#endif

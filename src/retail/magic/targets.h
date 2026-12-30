#ifndef RETAIL_MAGIC_TARGETS_H
#define RETAIL_MAGIC_TARGETS_H

#include <common.h>
#include <libgte.h>

// The middle of all actors in the mask, which must not be empty
void MagicGetTargetCenter(s16 mask, SVECTOR* center);
// A vector up (negative length) or down: "length" give or take "spread", up to 35 degrees off the vertical about x
// and z
void MagicRandomOffset(s16 length, s16 spread, SVECTOR* offset);

#endif

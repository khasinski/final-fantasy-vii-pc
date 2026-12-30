#ifndef MAGIC_CAREL_H
#define MAGIC_CAREL_H

#include "card_sparkle.h"
#include "effect_data.h"

// The entries of this overlay differ in the shape, the palette and the sound.

#define SPARK_CLUT(row) getClut(112, PALETTE_ROW + (row))
#define SPARK_TPAGE PAGE(1, 640, 256)

void MagicUpdateTwoSparkles(void);

#endif

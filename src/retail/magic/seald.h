#ifndef RETAIL_MAGIC_SEALD_H
#define RETAIL_MAGIC_SEALD_H

#include "dethper.h"

#define FLIGHT_FRAMES 12 // of the pieces, until the shield is whole

void MagicScatterModel(ShatterWork* work);
void* MagicAddScatteredModel(ShatterWork* work, s32 frame);

#endif

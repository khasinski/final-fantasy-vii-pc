#include "chocobo_retail.h"

// The first members are also the buffer index and the ordering table of KAWAI (g_KawaiBufferIndex, g_KawaiOt).
// The race draws with the environments of its two buffers; no code reads the two here.
#define UNUSED_DRAW_ENV {{0, 0, 0, 0}, {0, 0}, {0, 0, 0, 0}, 0, 1, 0, 1}

ChocoboDrawState g_ChocoboDrawState = {0, 12, {0}, NULL, {0}, {UNUSED_DRAW_ENV, UNUSED_DRAW_ENV}};

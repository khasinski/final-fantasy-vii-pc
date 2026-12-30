//! PSYQ=3.3 CC1=2.6.3
#define ERUPTION_SCALE(size, frame) ((s16)((size) * 512 + 0xC00) - (frame) * 30)
#include "eruption.c"

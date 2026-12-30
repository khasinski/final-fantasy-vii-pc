//! PSYQ=3.3 CC1=2.6.3
// As large as pulse_wide.c. It lasts five frames longer, but is black from frame 16 on. Used by cho_kyu.
#define MAGIC_LIFETIME 20
#define PULSE_SCALE 0x1000
#define PULSE_GROWTH 800
#include "pulse.c"

//! PSYQ=3.3 CC1=2.6.3
#include "spark_beam.h"

// Takes a free spark; NULL when all are in use.
MagicSpark* MagicAddSpark(void) {
    s16 i;

    for (i = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].active == 0) {
            g_MagicSparks[i].active = 1;
            g_MagicSparks[i].frame = 0;
            return &g_MagicSparks[i];
        }
    }
    return NULL;
}

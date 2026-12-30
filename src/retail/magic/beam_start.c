//! PSYQ=3.3 CC1=2.7.2
#include "beam.h"

void MagicStart(); // called without a prototype

void MagicStartBlue(void) {
    g_MagicYellow = 0;
    MagicStart();
}

void MagicStartYellow(void) {
    g_MagicYellow = 1;
    MagicStart();
}

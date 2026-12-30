//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"

// No data of the overlay is handed out.
s32 MagicDispatchSatan(s32 targetMask, s32 casterIndex) {
    MagicStartSatan(targetMask, casterIndex);
    return 0;
}

s32 MagicDispatchSatanAlt(s32 targetMask, s32 casterIndex) {
    MagicStartSatanAlt(targetMask, casterIndex);
    return 0;
}

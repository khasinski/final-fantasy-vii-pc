//! PSYQ=3.3 CC1=2.6.3

#include "camera.h"

// As ease.c, but catastro and odin1 keep a signed count in the high byte and a weight without a sign in the low byte: 0
// there leaves the motion even.
s32 MagicEaseCamera(s32 progress, s32 strength) {
    s32 linear = progress;
    s32 count;
    s32 i;

    count = strength >> 8;
    if (count > 0) {
        for (i = 0; i < count; i++) {
            progress = rsin(progress / 4);
        }
    } else {
        progress = 4096 - progress;
        for (i = 0; i < -count; i++) {
            progress = rsin(progress / 4);
        }
        progress = 4096 - progress;
    }

    count = strength & 255;
    progress = (progress * count + linear * (256 - count)) >> 8;
    return progress;
}

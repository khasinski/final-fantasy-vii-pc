//! PSYQ=3.3 CC1=2.6.3

#include "camera.h"

// Bends `progress` (0 to 4096). A positive strength starts fast and ends slowly, a negative one the other way round.
// The high byte of its magnitude is how often the quarter sine is applied, the low byte how much of the result is
// mixed into the even motion.
s32 MagicEaseCamera(s32 progress, s32 strength) {
    s32 linear = progress;
    s32 count;
    s32 i;

    if (strength > 0) {
        count = strength >> 8;
        for (i = 0; i < count; i++) {
            progress /= 4;
            progress = rsin(progress);
        }
#ifdef CAM_EASE_ZERO
    } else if (strength < 0) {
#else
    } else {
#endif
        strength = -strength;
        count = strength >> 8;
        progress = 4096 - progress;
        for (i = 0; i < count; i++) {
            progress /= 4;
            progress = rsin(progress);
        }
        progress = 4096 - progress;
#ifdef CAM_EASE_ZERO
    } else {
        return progress;
#endif
    }

    count = (strength & 255) + 1;
    progress = (progress * count + linear * (256 - count)) >> 8;
    return progress;
}

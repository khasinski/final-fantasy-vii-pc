//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include "script.h"

void SnowUpdateJump(SnowRider* rider) {
    rider->velocity.vy += SNOW_RIDER_GRAVITY(rider);
    rider->position.vy += rider->velocity.vy;
#ifdef SNOW_SECOND_COURSE
    if ((g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_KEEPS_GROUND) && !rider->airborneTicks) {
        rider->position.vy = rider->ground;
    }
#endif
    if (rider->surface >= 0 && rider->position.vy > rider->ground) {
        rider->position.vy = rider->ground;
        SNOW_RIDER_GRAVITY(rider) = rider->velocity.vy;
        rider->velocity.vy = 0;
        rider->airborneTicks = 0;
        g_SnowTriggerPending[SNOW_TRIGGER_LANDED] = 1;
        if (SNOW_RIDER_GRAVITY(rider) > 4096) {
            SNOW_RIDER_GRAVITY(rider) -= 4096;
        } else {
            SNOW_RIDER_GRAVITY(rider) = 4096;
        }
    } else {
        SNOW_RIDER_GRAVITY(rider) = 4096;
        rider->airborneTicks++;
    }
}

// One turn is 4096 units. At exactly half a turn, step in the negative direction.
s16 SnowStepAngle(s32 target, s32 current, s32 limit) {
    s32 delta = (target & 4095) - (current & 4095);
    if (delta < 0) {
        delta += 4096;
    }
    if (delta >= 2048) {
        delta -= 4096;
        if (delta < -limit) {
            delta = -limit;
        }
    } else if (limit < delta) {
        delta = limit;
    }
    return (current + delta) & 4095;
}

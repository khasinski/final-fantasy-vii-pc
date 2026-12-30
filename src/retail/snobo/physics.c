//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include <game.h>
#include "rider.h"

// The slope speeds the rider up along the ground, less the faster it goes. In
// the air only the drag is left.
void SnowUpdateRiderPhysics(SnowRider* rider, SnowWork* work) {
    s32 push;
    s32 x;
    s32 z;
    s32 sum;
#ifdef SNOW_SECOND_COURSE
    s32 pushX;
    s32 pushZ;
#else
    s32 currentX;
    s32 currentZ;
    s32 velocityX;
    s32 velocityZ;
#endif

    if (!(rider->flags & SNOW_FLAG_STOPPED)) {
        if (rider->airborneTicks <= 0) {
#ifdef SNOW_SECOND_COURSE
            push = rider->normal.vx >> rider->normal.pad;
            pushX = push;
            if ((push ^ rider->velocity.vx) >= 0) {
                pushX = push - push * rider->speed / 2048;
            }
            push = rider->normal.vz >> rider->normal.pad;
            pushZ = push;
            if ((push ^ rider->velocity.vz) >= 0) {
                pushZ = push - push * rider->speed / 2048;
            }
            if (g_SnowDoublePush) {
                pushX *= 2;
                pushZ *= 2;
            }
            rider->velocity.vx += pushX;
            rider->velocity.vz += pushZ;
#else
            push = rider->normal.vx >> rider->normal.pad;
            currentX = rider->velocity.vx;
            if ((push ^ currentX) < 0) {
                velocityX = currentX + push;
            } else {
                velocityX = currentX + (push - push * rider->speed / 2048);
            }
            rider->velocity.vx = velocityX;
            push = rider->normal.vz >> rider->normal.pad;
            currentZ = rider->velocity.vz;
            if ((push ^ currentZ) < 0) {
                velocityZ = currentZ + push;
            } else {
                velocityZ = currentZ + (push - push * rider->speed / 2048);
            }
            rider->velocity.vz = velocityZ;
#endif
            if (!(rider->state.bytes[0] >= SNOW_STATE_JUMP && rider->state.bytes[0] <= SNOW_STATE_TRICK) &&
                (g_SnowSurfaceType & SNOW_SURFACE_RAMP)) {
                SNOW_RIDER_GRAVITY(rider) = 0;
                rider->velocity.vy = rider->speed;
            }
        } else {
            // Here the shift of the drag, which gets stronger with the time in the air.
            push = 16 - (rider->airborneTicks >> 2);
            if (push < 6) {
                push = 6;
            }
            rider->velocity.vx -= rider->velocity.vx >> push;
            rider->velocity.vz -= rider->velocity.vz >> push;
        }
        work->vector.vx = rider->velocity.vx;
        work->vector.vy = 0;
        work->vector.vz = rider->velocity.vz;
        VectorNormal(&work->vector, &rider->direction);
        rider->position.vx += rider->velocity.vx;
        rider->position.vz += rider->velocity.vz;
    }
    x = rider->velocity.vx >> 8;
    z = rider->velocity.vz >> 8;
    x *= x;
    z *= z;
    sum = x + z;
    if (sum != 0) {
        rider->speed = SquareRoot0(sum);
    } else {
        rider->speed = 0;
    }
}

//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include <libc.h>
#include "targets.h"

// The middle between the roots of all actors in the mask, which must not be empty.
void MagicGetTargetCenter(s16 mask, SVECTOR* center) {
    VECTOR sum;
    SVECTOR pos;
    s16 count = 0;
    s16 i;

    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((mask >> i) & 1) {
            BattleGetPartPosition(i, FIRST_BONE(i), &pos);
            sum.vx += pos.vx;
            sum.vy += pos.vy;
            sum.vz += pos.vz;
            count++;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

// A vector along the y axis, `length` long give or take `spread`, tilted at random by up to 35 degrees about x and z.
void MagicRandomOffset(s16 length, s16 spread, SVECTOR* offset) {
    SVECTOR displacement;
    SVECTOR angles;
    MATRIX matrix;

    displacement.vx = displacement.vz = 0;
    displacement.vy = length + (rand() % spread * 2 - spread);
    angles.vy = 0;
    angles.vx = rand() % 800 - 400;
    angles.vz = rand() % 800 - 400;
    RotMatrix(&angles, &matrix);
    ApplyMatrixSV(&matrix, &displacement, offset);
}

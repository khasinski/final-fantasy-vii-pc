//! PSYQ=3.3 CC1=2.6.3
// Random numbers, distances and directions.
#include "world_math.h"
#include <inline_o.h>

#define RANDOM_LAG 32

void WorldRandomTwiddle(void) {
    s32 i;

    for (i = 0; i < RANDOM_LAG; i++) {
        g_WorldRandom[i] ^= g_WorldRandom[NUM_RANDOM - RANDOM_LAG + i];
    }
    for (i = RANDOM_LAG; i < NUM_RANDOM; i++) {
        g_WorldRandom[i] ^= g_WorldRandom[i - RANDOM_LAG];
    }
}

void WorldRandomInit(s32 seed) {
    s32 bit;
    s32 i;
    u32 value;
    u32 values[NUM_RANDOM];

    value = 0;
    for (i = 0; i < 17; i++) {
        for (bit = 31; bit >= 0; bit--) {
            seed = (seed * 1566083941) + 1;
            value = (value >> 1) | (seed & 0x80000000);
        }
        values[i] = value;
    }
    values[16] = (values[16] << 23) ^ (values[0] >> 9) ^ values[15];
    for (i = 17; i < NUM_RANDOM; i++) {
        values[i] = (values[i - 17] << 23) ^ (values[i - 16] >> 9) ^ values[i - 1];
    }
    for (i = 0; i < NUM_RANDOM; i++) {
        g_WorldRandom[i] = values[i];
    }
    WorldRandomTwiddle();
    WorldRandomTwiddle();
    WorldRandomTwiddle();
    g_WorldRandomIndex = NUM_RANDOM - 1;
}

s32 WorldRandom(void) {
    g_WorldRandomIndex++;
    if (g_WorldRandomIndex > NUM_RANDOM - 1) {
        WorldRandomTwiddle();
        g_WorldRandomIndex = 0;
    }
    return g_WorldRandom[g_WorldRandomIndex];
}

// The sum of the distances along the axes. The world has no edges, so x and z take the shorter way around
s32 WorldGetDistanceBetweenPoints(VECTOR* a, VECTOR* b) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = DISTANCE(a->vx, b->vx);
    if (dx >= WORLD_WIDTH / 2) {
        dx = WORLD_WIDTH - dx;
    }
    dy = DISTANCE(a->vy, b->vy);
    dz = DISTANCE(a->vz, b->vz);
    if (dz >= WORLD_HEIGHT / 2) {
        dz = WORLD_HEIGHT - dz;
    }
    return dx + dy + dz;
}

void WorldRotateVectorByYAngle(SVECTOR* vector, s16 angle) {
    MATRIX m;
    SVECTOR rotation;
    VECTOR moved;

    if (vector != NULL) {
        moved.vx = moved.vy = moved.vz = 0;
        rotation.vx = rotation.vz = 0;
        rotation.vy = angle;
        RotMatrix(&rotation, &m);
        SetRotMatrix(&m);
        TransMatrix(&m, &moved);
        SetTransMatrix(&m);
        gte_ldv0(vector);
        gte_rt();
        gte_stlvnl(&moved);
        vector->vx = moved.vx;
        vector->vy = moved.vy;
        vector->vz = moved.vz;
    }
}

s16 WorldGetRotFromVector(s32 x, s32 z) {
    s32 angle;
    s32 left;
    s32 back;

    angle = 0;
    if (x != 0 || z != 0) {
        if (z >= 0) {
            if (x >= 0) {
                if (x >= z) {
                    angle = FULL_TURN / 4 - g_WorldArcTangents[(z << 8) / x];
                } else {
                    angle = g_WorldArcTangents[(x << 8) / z];
                }
            } else {
                left = -x;
                if (z >= left) {
                    angle = -g_WorldArcTangents[(left << 8) / z];
                } else {
                    angle = g_WorldArcTangents[(z << 8) / left] - FULL_TURN / 4;
                }
            }
        } else if (x < 0) {
            left = -x;
            back = -z;
            if (left >= back) {
                angle = -g_WorldArcTangents[(back << 8) / left] - FULL_TURN / 4;
            } else {
                angle = g_WorldArcTangents[(left << 8) / back] - HALF_TURN;
            }
        } else {
            back = -z;
            if (back >= x) {
                angle = HALF_TURN - g_WorldArcTangents[(x << 8) / back];
            } else {
                angle = g_WorldArcTangents[(back << 8) / x] + FULL_TURN / 4;
            }
        }
    }
    return angle;
}

s16 WorldGetRotBetweenPoints(VECTOR* from, VECTOR* to) {
    return WorldGetRotFromVector(to->vx - from->vx, to->vz - from->vz);
}

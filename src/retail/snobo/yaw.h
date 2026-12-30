#ifndef RETAIL_SNOW_YAW_H
#define RETAIL_SNOW_YAW_H

#include <game.h>
#include <libgte.h>

// The sine and the cosine of every angle.
enum { SNOW_SIN, SNOW_COS };

#define g_SnowSinCos ((u16(*)[2])g_GteSinCos)

static inline void SnowYawMatrixAt(u16* entry, MATRIX* mat) {
    s32 sinVal = entry[SNOW_SIN];
    s32 cosVal = entry[SNOW_COS];
    s16* m = mat->m[0]; // with both indices the camera gets other code

    m[1] = 0;
    m[3] = 0;
    m[4] = 0x1000;
    m[5] = 0;
    m[0] = cosVal;
    m[2] = sinVal;
    m[6] = -sinVal;
    m[7] = 0;
    m[8] = cosVal;
}

// Builds a rotation around the Y axis from the table of the executable.
static inline void SnowYawMatrix(s16 angle, MATRIX* mat) { SnowYawMatrixAt(g_SnowSinCos[angle & 0xFFF], mat); }

#endif

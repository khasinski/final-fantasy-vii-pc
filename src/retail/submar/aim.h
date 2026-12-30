#ifndef RETAIL_SUBMAR_AIM_H
#define RETAIL_SUBMAR_AIM_H

#include "submar.h"
#include "gte.h"

typedef struct {
    /* 0x00 */ VECTOR dir;
    /* 0x10 */ VECTOR side;
} AimWork;

#define AIM_WORK ((AimWork*)PSX_SCRATCHPAD(0x000))

// The root of the squares that the GTE has for X and Z.
static inline s32 SubLengthXZ(void) {
    s32 square;
    s32 shift; // first the square of Z
    s32 zeros;

    gte_readmac13(square, shift);
    square += shift;
    gte_ldlzc(square);
    gte_waitzeros(zeros);
    zeros = (zeros >> 1) << 1;
    shift = (31 - zeros) / 2;
    SUB_ROOT_PLACE(square, zeros);
    return (g_SubSqrt[square - 64] << shift) >> 12;
}

#endif

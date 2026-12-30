// Included behind SubAimEnemies and SubAimTorpedoes: the module has a copy of both functions behind each of them.

// The angle of a direction, from -2048 to 2048. A bug: with both parts equal the quotient is 0x400, which the mask
// makes 0, so that 45 degrees give 90.
static s32 SubAtan2(s32 y, s32 x) {
    s32 a = y;
    s32 b;
    s32 swapped;
    s32 angle;

    if (y < 0) {
        a = -y;
    }
    b = x;
    if (x < 0) {
        b = -x;
    }
    if (b == 0) {
        if (a == 0) {
            return 0;
        }
        angle = SUB_HALF_CIRCLE / 2;
    } else {
        swapped = 0;
        if (a >= b) {
            swapped = b;
            b = a;
            a = swapped;
            swapped = 1;
        }
        if (a <= 0x1FFFFF) {
            a <<= 10;
        } else {
            b >>= 10;
        }
        SUB_DIV(b, a, b);
        b &= 0x3FF;
        angle = g_SubAtan[b];
        if (swapped == 1) {
            angle = SUB_HALF_CIRCLE / 2 - angle;
        }
    }
    if (x < 0) {
        angle = SUB_HALF_CIRCLE - angle;
    }
    if (y < 0) {
        angle = -angle;
    }
    return angle;
}

// Gives a vector the length SUB_ONE and returns the length it had.
static s32 SubNormalize(VECTOR* v) {
    s32 xx, yy, zz;
    s32 zeros;
    s32 shift;
    s32 nx, ny, nz;
    s32 x, y, z;
    s32 factor;

    x = v->vx;
    y = v->vy;
    z = v->vz;
    gte_ldir(x, y, z);
    gte_sqr0();
    gte_readmac(xx, yy, zz);
    xx += yy;
    xx += zz;
    gte_ldlzc(xx);
    gte_ldir(x, y, z);
    gte_readzeros(zeros);
    zeros = (zeros >> 1) << 1;
    shift = (31 - zeros) / 2;
    SUB_ROOT_PLACE(xx, zeros);
    factor = g_SubInvSqrt[xx - 64];
    gte_lddp(factor);
    xx = g_SubSqrt[xx - 64];
    gte_gpf0_b();
    xx = (xx << shift) >> 12;
    gte_readmac(nx, ny, nz);
    v->vx = nx >> shift;
    v->vy = ny >> shift;
    v->vz = nz >> shift;
    return xx;
}

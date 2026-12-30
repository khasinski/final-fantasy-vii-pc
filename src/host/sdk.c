#include <common.h>
#include <string.h>
#include <host/gte.h>
#include <host/sdk.h>
#include <inline_c.h>
#include <libapi.h>
#include <libetc.h>
#include <libspu.h>

// The functions below follow the machine code of the game's library, with its rounding and its use of the GTE
// registers: they leave the rotation matrix of their argument behind.

#define GTE_ROTATE_WHOLE 0x041E012 // matrix * IR, not shifted down

s32 HostVectorNormal(VECTOR* v0, VECTOR* v1) {
    SVECTOR shorts;
    s32 squared = VectorNormalS(v0, &shorts);

    v1->vx = shorts.vx;
    v1->vy = shorts.vy;
    v1->vz = shorts.vz;
    return squared;
}

// Splits every part in 15 low bits and the rest, both with the sign of the part.
static void SplitVector(VECTOR* v, VECTOR* high, VECTOR* low) {
    high->vx = v->vx / 0x8000;
    high->vy = v->vy / 0x8000;
    high->vz = v->vz / 0x8000;
    low->vx = v->vx % 0x8000;
    low->vy = v->vy % 0x8000;
    low->vz = v->vz % 0x8000;
}

VECTOR* ApplyMatrixLV(MATRIX* m, VECTOR* v0, VECTOR* v1) {
    VECTOR high;
    VECTOR low;

    gte_SetRotMatrix(m);
    SplitVector(v0, &high, &low);
    gte_ldlvl(&high);
    Psyz_GteCommand(GTE_ROTATE_WHOLE);
    gte_stlvnl(&high);
    gte_ldlvl(&low);
    gte_rtir();
    gte_stlvnl(&low);
    v1->vx = high.vx * 8 + low.vx;
    v1->vy = high.vy * 8 + low.vy;
    v1->vz = high.vz * 8 + low.vz;
    return v1;
}

SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1) {
    gte_SetRotMatrix(m);
    gte_ldv0(v0);
    gte_rtv0();
    gte_stsv(v1);
    return v1;
}

MATRIX* MulMatrix2(MATRIX* m0, MATRIX* m1) {
    MATRIX result;
    s32 i;

    gte_SetRotMatrix(m0);
    for (i = 0; i < 3; i++) {
        gte_ldclmv(&m1->m[0][i]);
        gte_rtir();
        gte_stclmv(&result.m[0][i]);
    }
    memcpy(m1->m, result.m, sizeof(result.m));
    return m1;
}

void DpqColor3(CVECTOR* v0, CVECTOR* v1, CVECTOR* v2, s32 p, CVECTOR* v3, CVECTOR* v4, CVECTOR* v5) {
    gte_ldrgb3(v0, v1, v2);
    gte_lddp(p);
    gte_dpct();
    gte_strgb3(v3, v4, v5);
}

void LoadAverageShort12(SVECTOR* v0, SVECTOR* v1, s32 p0, s32 p1, SVECTOR* v2) {
    gte_lddp(p0);
    gte_ldsv(v0);
    gte_gpf12();
    gte_lddp(p1);
    gte_ldsv(v1);
    Psyz_GteCommand(0x1A8003E); // GPL12
    gte_stsv(v2);
}

void gteMIMefunc(SVECTOR* otp, SVECTOR* dfp, s32 n, s32 p) {
    SVECTOR step;

    gte_lddp(p);
    for (; n > 0; n--, otp++, dfp++) {
        gte_ldsv(dfp);
        gte_gpf12();
        gte_stsv(&step);
        otp->vx += step.vx;
        otp->vy += step.vy;
        otp->vz += step.vz;
    }
}

// The host draws a table before DrawOTag returns, so there is never one to stop or to go on with.
#undef BreakDraw
#undef ContinueDraw
u_long* BreakDraw(void) { return NULL; }

int IsIdleGPU(int maxCount) { return 0; }

void ContinueDraw(u_long* insaddr, u_long* contaddr) {
    DrawOTag((OT_TYPE*)insaddr);
    if (contaddr != NULL) {
        DrawOTag((OT_TYPE*)contaddr);
    }
}

// The disc is an image that is there from the start.
int CdDiskReady(int mode) { return CdlComplete; }

int CdGetDiskType(void) { return CdlCdromFormat; }


// Copies of three columns, turned by the rotation in the GTE.
static MATRIX* RotateColumns(MATRIX* from, MATRIX* to) {
    SVECTOR column;
    s16 result[3][3];
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        column.vx = from->m[0][i];
        column.vy = from->m[1][i];
        column.vz = from->m[2][i];
        gte_ldv0(&column);
        gte_rtv0();
        for (j = 0; j < 3; j++) {
            result[j][i] = Psyz_GteDataRead(9 + j);
        }
    }
    memcpy(to->m, result, sizeof(result));
    return to;
}

MATRIX* MulRotMatrix(MATRIX* m) { return RotateColumns(m, m); }

MATRIX* MulRotMatrix0(MATRIX* m0, MATRIX* m1) { return RotateColumns(m0, m1); }

MATRIX* MulMatrix0(MATRIX* m0, MATRIX* m1, MATRIX* m2) {
    gte_SetRotMatrix(m0);
    return RotateColumns(m1, m2);
}

// Scales the rows; ScaleMatrix scales the columns.
MATRIX* ScaleMatrixL(MATRIX* m, VECTOR* v) {
    s32 scale[3] = {v->vx, v->vy, v->vz};
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m->m[i][j] = (m->m[i][j] * scale[i]) >> 12;
        }
    }
    return m;
}

void RotTransSV(SVECTOR* v0, SVECTOR* v1, int* flag) {
    gte_ldv0(v0);
    gte_rt();
    v1->vx = Psyz_GteDataRead(9);
    v1->vy = Psyz_GteDataRead(10);
    GteSwc2(11, &v1->vz); // with the sign in the pad
    *flag = Psyz_GteCtrlRead(31);
}

void ReadGeomOffset(int* x, int* y) {
    *x = (s32)Psyz_GteCtrlRead(24) >> 16;
    *y = (s32)Psyz_GteCtrlRead(25) >> 16;
}

long ReadGeomScreen(void) { return (s32)Psyz_GteCtrlRead(26); }

// Full fog at the distance `far`, none at `near`.
void SetFogNearFar(long near, long far, long h) {
    s32 range = (s32)far - (s32)near;
    s32 slope;

    if (range < 100) {
        return;
    }
    slope = MipsDiv((-(s32)near * (s32)far) / range * 256, h);
    if (slope < -0x8000) {
        slope = -0x8000;
    }
    if (slope > 0x7FFF) {
        slope = 0x7FFF;
    }
    Psyz_GteCtrlWrite(27, slope);
    Psyz_GteCtrlWrite(28, (((s32)far << 12) / range) << 12);
}

// One step of the root: turns the point towards the axis.
static void RootStep(s32* x, s32* y, s32 shift) {
    s32 oldX = *x;

    if (oldX >= 0) {
        *x = oldX - (*y >> shift);
        *y -= oldX >> shift;
    } else {
        *x = oldX + (*y >> shift);
        *y += oldX >> shift;
    }
}

static s32 RootOf(s32 a) {
    s32 x = a - 0x5D50AD;
    s32 y = a + 0x5D50AD;
    s32 i;

    for (i = 1; i < 7; i++) {
        RootStep(&x, &y, i);
        if (i == 4) { // hyperbolic steps repeat the fourth
            RootStep(&x, &y, i);
        }
    }
    return y;
}

// Square root of a fixed point number with 12 bits after the point.
s32 csqrt(s32 a) {
    s32 shift;

    if (a == 0) {
        return 0;
    }
    Psyz_GteDataWrite(30, a);
    shift = 8 - (s32)Psyz_GteDataRead(31);
    if (shift >= 0) {
        shift >>= 1;
        a >>= shift * 2;
    } else {
        shift = (shift >> 1) + 1;
        a = (u32)a << (-shift * 2);
    }
    shift -= 6;
    return shift < 0 ? RootOf(a) >> -shift : RootOf(a) << shift;
}

s32 HostGetODE(void) { return VSync(-1) & 1; }

// The host always has the memory of a development kit.
void SetMem(unsigned long megabytes) {}

void SpuSetVoiceVolumeAttr(int voice, short left, short right, short modeLeft, short modeRight) {
    SpuVoiceAttr attr = {0};

    attr.voice = 1 << voice;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_VOLMODEL | SPU_VOICE_VOLMODER;
    attr.volume.left = left;
    attr.volume.right = right;
    attr.volmode.left = modeLeft;
    attr.volmode.right = modeRight;
    SpuSetVoiceAttr(&attr);
}

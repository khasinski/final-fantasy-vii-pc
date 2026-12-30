//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "aim.h"

static s32 SubAtan2(s32 y, s32 x);
static s32 SubNormalize(VECTOR* v);

// Finds how far every torpedo is from its target, and the angles that lead it there. SubSteerTorpedo turns it.
void SubAimTorpedoes(void) {
    SubTorpedo* torpedo;
    AimWork* work;
    s32 x;
    s32 yz;

    work = AIM_WORK;
    torpedo = g_SubTorpedoes;
    do {
        work->dir.vx = (torpedo->targetPos.vx - torpedo->pos.vx) >> 12;
        work->dir.vy = (torpedo->targetPos.vy - torpedo->pos.vy) >> 12;
        work->dir.vz = (torpedo->targetPos.vz - torpedo->pos.vz) >> 12;
        torpedo->targetDist = SubNormalize(&work->dir);

        // The outer product of the direction and the first axis that is not parallel to it.
        x = work->dir.vx;
        yz = work->dir.vy;
        gte_ctc2(x, 0);
        gte_ctc2(yz, 2);
        yz = work->dir.vz;
        gte_ctc2(yz, 4);
        gte_ldlvl3(&g_SubUp);
        gte_op12();
        gte_stmac(&work->side);
        if (SubNormalize(&work->side) == 0) {
            gte_ldlvl3(&g_SubAxisZ);
            gte_op12();
            gte_stmac(&work->side);
            if (SubNormalize(&work->side) == 0) {
                gte_ldlvl3(&g_SubAxisX);
                gte_op12();
                gte_stmac(&work->side);
                SubNormalize(&work->side);
            }
        }

        gte_ldflat(&work->dir);
        gte_sqr0();
        torpedo->targetRot.vx = -SubAtan2(work->dir.vy, SubLengthXZ());
        torpedo->targetRot.vy = -SubAtan2(work->side.vz, work->side.vx);
        torpedo->targetRot.vz = 0;
        torpedo++;
    } while (torpedo < &g_SubTorpedoes[SUB_TORPEDOES]);
}

#include "vector.inc"

// Makes the three axes of a torpedo from its angles; they stand one after another.
void SubRotTorpedo(SVECTOR* rot, SVECTOR* axes) {
    u32 entry;

    {
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(rot->vx);
        gte_ctc2(0, 1);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        gte_ctc2(SUB_ONE, 0);
        entry = (-sine << 16) | cosine;
        gte_ctc2(entry, 2);
        entry = sine << 16;
        gte_ctc2(entry, 3);
        gte_ctc2(cosine, 4);
    }
    {
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(rot->vz);
        gte_mtc2(0, 1);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        entry = cosine | (sine << 16);
        gte_mtc2(entry, 0);
        gte_rtv0();
        sine = -sine;
        cosine <<= 16;
        sine &= 0xFFFF;
        entry = cosine | sine;
        gte_mtc2(entry, 2);
        gte_mtc2(0, 3);
        gte_mtc2(0, 4);
        gte_mtc2(SUB_ONE, 5);
        gte_rtnext(GTE_RTV1_B, 0, 1);
        gte_rtnext(GTE_RTV2_B, 2, 3);
        gte_rtnext(GTE_NO_NEXT, 4, 5);
    }
    {
        u32 entry = SUB_SINCOS(rot->vy);
        s32 sine;
        s32 cosine;
        s32 one = SUB_ONE;

        sine = entry & 0xFFFF;
        cosine = entry >> 16;
        gte_ctc2(cosine, 0);
        gte_ctc2(sine, 1);
        gte_ctc2(one, 2);
        sine = -sine & 0xFFFF;
        gte_ctc2(sine, 3);
        gte_ctc2(cosine, 4);
        gte_rtv0();
        gte_rtstore(GTE_RTV1_B, axes, 0, 2, 4);
        gte_rtstore(GTE_RTV2_B, axes, 8, 10, 12);
        gte_rtstore(GTE_NO_NEXT, axes, 16, 18, 20);
    }
}

// One step of a rotation toward another one: a sixteenth of the way, more when little is left.
#define TURN_STEP(step, turn)                                                                     \
    if (turn > 0) {                                                                               \
        step = turn >> 4;                                                                         \
        if (step == 0) {                                                                          \
            step = turn >> 3;                                                                     \
            if (step == 0) {                                                                      \
                step = turn >> 2;                                                                 \
                if (step == 0) {                                                                  \
                    step = turn / 2;                                                              \
                    if (step == 0) {                                                              \
                        step = turn;                                                              \
                    }                                                                             \
                }                                                                                 \
            }                                                                                     \
        }                                                                                         \
    } else if (turn < 0) {                                                                        \
        step = (turn + 15) >> 4;                                                                  \
        if (step == 0) {                                                                          \
            step = (turn + 7) >> 3;                                                               \
            if (step == 0) {                                                                      \
                step = (turn + 3) >> 2;                                                           \
                if (step == 0) {                                                                  \
                    step = turn / 2;                                                              \
                    if (step == 0) {                                                              \
                        step = turn;                                                              \
                    }                                                                             \
                }                                                                                 \
            }                                                                                     \
        }                                                                                         \
    }

// Turns a torpedo one step toward its target and lets it come to its speed.
void SubSteerTorpedo(SubTorpedo* torpedo) {
    s32 angle;
    s32 turn;
    s32 goal;
    s32 step;
    s32 product;
    s32 z;
    s32 xy;
    s32 zz;
    SubSinCos* pitch;
    SubSinCos* yaw;
    s32 cosine;
    s16 sine;
    s16 yawCosine;
    s16 yawSine;
    SVECTOR* v;

    step = 0;
    goal = SUB_FULL_ANGLE(torpedo->targetRot.vx);
    angle = SUB_FULL_ANGLE(torpedo->rot.vx);
    turn = goal - angle;
    SUB_WRAP_ANGLE(turn);
    TURN_STEP(step, turn);
    angle += step;
    SUB_WRAP_ANGLE(angle);
    torpedo->rot.vx = angle;

    goal = SUB_FULL_ANGLE(torpedo->targetRot.vy);
    angle = SUB_FULL_ANGLE(torpedo->rot.vy);
    turn = goal - angle;
    if (turn > SUB_HALF_CIRCLE) {
        turn -= SUB_CIRCLE;
    } else if (turn < -SUB_HALF_CIRCLE) {
        turn += SUB_CIRCLE;
    }
    // A bug: when no turn is left, step is still that of the pitch, and the torpedo turns by it.
    TURN_STEP(step, turn);
    angle += step;
    SUB_WRAP_ANGLE(angle);
    torpedo->rot.vy = angle;

    torpedo->rot.vz = (torpedo->rot.vz + 0x100) & (SUB_CIRCLE - 1);
    SubRotTorpedo(&torpedo->rot, &torpedo->right);

    pitch = &SUB_SINCOS_PAIR(torpedo->targetRot.vx);
    yaw = &SUB_SINCOS_PAIR(torpedo->targetRot.vy);
    cosine = pitch->cosine;
    yawSine = yaw->sine;
    yawCosine = yaw->cosine;
    sine = pitch->sine;
    product = cosine * yawSine;
    torpedo->targetDir.vx = product >> 12;
    torpedo->targetDir.vy = -sine;
    z = cosine * yawCosine;
    torpedo->targetDir.vz = z >> 12;

    // How well it already goes to the target.
    v = &torpedo->targetDir;
    xy = (u16)torpedo->dir.vx | (torpedo->dir.vy << 16);
    zz = (u16)torpedo->dir.vz;
    gte_ctc2(xy, 8);
    gte_ctc2(zz, 9);
    gte_ldv0(v);
    gte_llv0();
    gte_readmac1(product);
    torpedo->aim = product;

    torpedo->cell = ((torpedo->pos.vx >> 12) + SUB_SEA_HALF) / SUB_CELL_SIZE +
                    (SUB_SEA_HALF - (torpedo->pos.vz >> 12)) / SUB_CELL_SIZE * SUB_MAP_SIDE;
    {
        s32 speed = torpedo->speed;
        s32 change = torpedo->maxSpeed - speed;

        if (change > 4) {
            speed += change / 4;
        } else if (change > 0) {
            speed++;
        } else if (change < 0) {
            speed--;
        }
        torpedo->speed = speed;
    }
}

// Finds how far a torpedo is from the player, and the cosines of its direction to the front and the right side.
void SubLocateTorpedo(SubTorpedo* torpedo) {
    s32 x, y, z;
    s32 xx, yy, zz;
    s32 zeros;
    s32 shift;
    s32 factor;
    s32 nx, ny, nz;
    s32 row;
    s32 dot;

    x = (torpedo->pos.vx - g_SubPlayer.pos.vx) >> 12;
    y = (torpedo->pos.vy - g_SubPlayer.pos.vy) >> 12;
    z = (torpedo->pos.vz - g_SubPlayer.pos.vz) >> 12;
    gte_ldir(x, y, z);
    gte_sqr0();
    torpedo->relPos.vx = x;
    torpedo->relPos.vy = y;
    torpedo->relPos.vz = z;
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
    torpedo->dist = xx;
    gte_readmac(nx, ny, nz);
    nx >>= shift;
    ny >>= shift;
    nz >>= shift;

    // The way from the player as a matrix, whose first line is multiplied with the axes.
    row = (nx & 0xFFFF) | (ny << 16);
    gte_ctc2(row, 8);
    row = (nz & 0xFFFF) | (-nx << 16);
    gte_ctc2(row, 9);
    row = (-ny & 0xFFFF) | (-nz << 16);
    gte_ctc2(row, 10);
    gte_ldv0(&g_SubPlayer.dir);
    gte_llv0();
    gte_ldv1(&g_SubPlayer.right);
    gte_mfc2(dot, 25);
    gte_llv1_b();
    torpedo->fwdDot = dot;
    gte_mfc2_n(dot, 25);
    torpedo->sideDot = dot;
}

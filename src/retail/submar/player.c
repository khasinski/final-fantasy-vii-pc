//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

// Makes the axes of the submarine from its three angles. The rotations are those of SubRotTorpedo.
#ifdef RETAIL_JP
void SubRotPlayer(SVECTOR* rot, SVECTOR* axes) {
    {
        u32 entry;
        u32 sine;
        u32 cosine;

        entry = SUB_SINCOS(rot->vx);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        gte_ctc2(SUB_ONE, 0);
        gte_ctc2(0, 1);
        entry = (-sine << 16) | cosine;
        gte_ctc2(entry, 2);
        entry = sine << 16;
        gte_ctc2(entry, 3);
        gte_ctc2(cosine, 4);
    }
    {
        u32 entry;
        u32 sine;
        u32 cosine;

        entry = SUB_SINCOS(rot->vz);
        sine = entry & 0xFFFF;
        cosine = entry >> 16;
        entry = cosine | (sine << 16);
        gte_mtc2(entry, 0);
        gte_mtc2(0, 1);
        gte_rtv0();
        sine = -sine;
        cosine <<= 16;
        sine &= 0xFFFF;
        entry = cosine | sine;
        gte_mtc2(entry, 2);
        gte_mtc2(0, 3);
        gte_mtc2(0, 4);
        gte_mtc2(SUB_ONE, 5);
        gte_rtnext(GTE_RTV1, 0, 1);
        gte_rtnext(GTE_RTV2, 2, 3);
        gte_rtnext(GTE_NO_NEXT, 4, 5);
    }
    {
        u32 entry;
        u32 sine;
        u32 cosine;

        entry = SUB_SINCOS(rot->vy);
        sine = entry & 0xFFFF;
        entry >>= 16;
        cosine = entry;
        gte_ctc2(cosine, 0);
        gte_ctc2(sine, 1);
        gte_ctc2(SUB_ONE, 2);
        sine = -sine;
        sine &= 0xFFFF;
        gte_ctc2(sine, 3);
        gte_ctc2(cosine, 4);
        gte_rtv0();
        gte_rtstore(GTE_RTV1, axes, 0, 2, 4);
        gte_rtstore(GTE_RTV2, axes, 8, 10, 12);
        gte_rtstore(GTE_NO_NEXT, axes, 16, 18, 20);
    }
}
#else
void SubRotPlayer(SVECTOR* rot, SVECTOR* axes) {
    u32 value;
    u32 cosine;
    u32 sine;
    value = SUB_SINCOS(rot->vx);
    cosine = value >> 16;
    sine = value & 0xFFFF;
    value = SUB_ONE;
    gte_ctc2(value, 0);
    gte_ctc2(0, 1);
    value = -sine;
    value <<= 16;
    value |= cosine;
    gte_ctc2(value, 2);
    value = sine << 16;
    gte_ctc2(value, 3);
    gte_ctc2(cosine, 4);

    value = SUB_SINCOS(rot->vz);
    cosine = value >> 16;
    sine = value & 0xFFFF;
    value = sine << 16;
    value = cosine | value;
    gte_mtc2(value, 0);
    gte_mtc2(0, 1);
    gte_rtv0();
    sine = -sine;
    cosine <<= 16;
    value = sine & 0xFFFF;
    value = cosine | value;
    gte_mtc2(value, 2);
    gte_mtc2(0, 3);
    value = SUB_ONE;
    gte_mtc2(0, 4);
    gte_mtc2(value, 5);
    gte_rtnext(GTE_RTV1, 0, 1);
    gte_rtnext(GTE_RTV2, 2, 3);
    gte_rtnext(GTE_NO_NEXT, 4, 5);

    value = SUB_SINCOS(rot->vy);
    cosine = value >> 16;
    sine = value & 0xFFFF;
    gte_ctc2(cosine, 0);
    gte_ctc2(sine, 1);
    value = SUB_ONE;
    gte_ctc2(value, 2);
    sine = -sine;
    sine &= 0xFFFF;
    gte_ctc2(sine, 3);
    gte_ctc2(cosine, 4);
    gte_rtv0();
    gte_rtstore(GTE_RTV1, axes, 0, 2, 4);
    gte_rtstore(GTE_RTV2, axes, 8, 10, 12);
    gte_rtstore(GTE_NO_NEXT, axes, 16, 18, 20);
}
#endif

#ifdef RETAIL_JP
void SubDirection(SVECTOR* rot, SVECTOR* dir);
s32 SubProbe(s32 x, s32 y, s32 z);
#endif

#ifndef RETAIL_JP
#define SUB_LEVEL_STEP 16 // angles for each frame while the floor or the surface brings the nose back to level
#endif

// Moves the submarine and its searchlight, keeps it between the surface and the floor, finds the place that the light
// falls on, lets it touch mines and loads the tubes.
void SubMovePlayer(void) {
    s32 x, y, z;
    s32 floor;
    s32 minDepth;
    SVECTOR* rot = &g_SubPlayer.rot;
    SubPlayer* player = &g_SubPlayer;

    SubRotPlayer(rot, &player->right);
#ifdef RETAIL_JP
    SubDirection(&player->lightRot, &player->lightDir);
#else
    {
        u32 entry;
        s32 sine;
        s16 cosine;

        entry = SUB_SINCOS(g_SubPlayer.lightRot.vx);
        sine = entry & 0xFFFF;
        cosine = entry >> 16;
        entry = SUB_SINCOS(g_SubPlayer.lightRot.vy);
        g_SubPlayer.lightDir.vy = -sine;
        g_SubPlayer.lightDir.vx = cosine * (s16)entry >> 12;
        g_SubPlayer.lightDir.vz = cosine * ((s32)entry >> 16) >> 12;
    }
#endif
    x = player->dir.vx;
    y = player->dir.vy;
    z = player->dir.vz;
    x = (x * g_SubPlayer.speed >> 12) + g_SubPlayer.pos.vx;
    y = (y * g_SubPlayer.speed >> 12) + g_SubPlayer.pos.vy;
    z = (z * g_SubPlayer.speed >> 12) + g_SubPlayer.pos.vz;
    g_SubPlayer.alerts = 0;
    {
        s32 cell = (SUB_SEA_HALF - (z >> 12)) / SUB_CELL_SIZE * SUB_MAP_SIDE + ((x >> 12) + SUB_SEA_HALF) / SUB_CELL_SIZE;

        // A step over the border is taken back below; the original reads outside of the map for it.
        floor = g_SubMapCells[cell < 0 ? 0 : cell < SUB_MAP_CELLS ? cell : SUB_MAP_CELLS - 1].floorY << 12;
    }
    minDepth = g_SubMinDepth;
#ifdef RETAIL_JP
    // It stops at the border, at the floor and at the surface.
    if (SUB_IS_BEYOND(x) || SUB_IS_BEYOND(z) || y > SUB_SEA_DEPTH << 12 || y >= floor || y < minDepth) {
        g_SubPlayer.speedLevel = SUB_SPEED_STOP;
        g_SubPlayer.speed = g_SubSpeeds[SUB_SPEED_STOP];
        g_SubPlayer.alerts |= SUB_ALERT_FLOOR_HIT;
#else
    if (SUB_IS_BEYOND(x) || SUB_IS_BEYOND(z)) {
        g_SubPlayer.alerts |= SUB_ALERT_FLOOR_HIT;
    } else if (y >= floor) {
        if (g_SubPlayer.rot.vx < 0) {
            if (g_SubPlayer.rot.vx <= -SUB_LEVEL_STEP) {
                g_SubPlayer.rot.vx += SUB_LEVEL_STEP;
                g_SubPlayer.heading.vx += SUB_LEVEL_STEP;
            } else {
                g_SubPlayer.rot.vx = 0;
                g_SubPlayer.heading.vx = 0;
            }
        }
        g_SubPlayer.alerts |= SUB_ALERT_FLOOR_HIT;
    } else if (y < minDepth) {
        if (g_SubPlayer.rot.vx > 0) {
            if (g_SubPlayer.rot.vx >= SUB_LEVEL_STEP) {
                g_SubPlayer.rot.vx -= SUB_LEVEL_STEP;
                g_SubPlayer.heading.vx -= SUB_LEVEL_STEP;
            } else {
                g_SubPlayer.rot.vx = 0;
                g_SubPlayer.heading.vx = 0;
            }
        }
        g_SubPlayer.pos.vx = x;
        g_SubPlayer.pos.vy = minDepth;
        g_SubPlayer.pos.vz = z;
#endif
    } else {
        g_SubPlayer.pos.vx = x;
        g_SubPlayer.pos.vy = y;
        g_SubPlayer.pos.vz = z;
    }

    {
        s32 dy, dz;
        s32 height;
        s32 angle; // then its sine, the length of the light down to the ground and the flags of the GTE

        // Runs once: only the end of a loop keeps the sign extensions of lightDir for the GTE behind the stores to the
        // light. Without it 34 lines differ, not counting the registers; the closest other form, one macro for the
        // loads and gte_ldir, has 25. s16 variables, chained assignments, inline functions, pointers, volatile and
        // setVector differ too.
        do {
            s16 dirX = g_SubPlayer.lightDir.vx;

            g_SubLight.pos.vx = g_SubPlayer.pos.vx >> 12;
            g_SubLight.pos.vz = g_SubPlayer.pos.vz >> 12;
            g_SubLight.pos.vy = g_SubPlayer.pos.vy >> 12;
            g_SubLight.dir.vx = dirX;
            g_SubLight.dir.vy = g_SubPlayer.lightDir.vy;
            g_SubLight.dir.vz = g_SubPlayer.lightDir.vz;
        } while (0);
        x = g_SubPlayer.lightDir.vx;
        dy = g_SubPlayer.lightDir.vy;
        dz = g_SubPlayer.lightDir.vz;
        gte_ldir(x, dy, dz);
        dz = 0;
        x = 0;
        height = ((SUB_SEA_DEPTH + 16) << 12) - g_SubPlayer.pos.vy;
        dy = height >> 12;
        angle = -g_SubPlayer.lightRot.vx % SUB_CIRCLE;
        if (angle > 0 && angle < SUB_CIRCLE / 4) {
            angle = SUB_SINCOS_PAIR(angle).sine;
            if (angle != 0) {
                angle = height / angle;
                if (angle < 0x7FFF) {
                    gte_lddp(angle);
                    gte_gpf12();
                    gte_nop();
                    gte_readflg(angle);
                    // Always true, but the original has the check.
                    if (((angle & 0xFFF) >> 12) == 0) {
                        gte_readmac(x, dy, dz);
                    }
                }
            }
        }
        x += g_SubPlayer.pos.vx >> 12;
        dy += g_SubPlayer.pos.vy >> 12;
        dz += g_SubPlayer.pos.vz >> 12;
        g_SubPlayer.viewPos.vx = x;
        g_SubPlayer.viewPos.vy = dy;
        g_SubPlayer.viewPos.vz = dz;
    }

    g_SubPlayer.cell = SubCellAt(g_SubPlayer.pos.vx >> 12, g_SubPlayer.pos.vz >> 12);
    {
        SubMapCell* cell = &g_SubMapCells[g_SubPlayer.cell];

        if (cell->flags & SUB_CELL_MINE) {
            if (!(cell->flags & SUB_CELL_EXPLODING)) {
                if (SUB_AT_MINE(g_SubPlayer.pos.vy >> 12, cell)) {
                    cell->flags |= SUB_CELL_EXPLODING | SUB_CELL_BURST_TIME;
                    g_SubPlayer.hp -= SUB_MINE_DAMAGE;
                    g_SubShake.size += g_SubShake.startSize * 6;
                    g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
                    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
                    g_AkaoCmd.params[1] = SUB_SOUND_MINE;
                    AkaoExec();
                }
            }
        }
    }
#ifdef RETAIL_JP
    // Looks for mines and the floor around the submarine.
    {
        s32 dx = g_SubPlayer.dir.vx;
        s32 dy = g_SubPlayer.dir.vy;
        s32 dz = g_SubPlayer.dir.vz;
        s32 ux = g_SubPlayer.up.vx;
        s32 uy = g_SubPlayer.up.vy;
        s32 uz = g_SubPlayer.up.vz;
        s32 rx, ry, rz;
        s32 alerts;

        alerts = SubProbe(dx + ux, dy + uy, dz + uz) | SubProbe(dx - ux, dy - uy, dz - uz);
        alerts |= SubProbe(-dx + ux, -dy + uy, -dz + uz);
        alerts |= SubProbe(-dx - ux, -dy - uy, -dz - uz);
        alerts &= ~SUB_ALERT_FLOOR_NEAR;
        alerts |= SubProbe(dx, dy, dz);
        alerts |= SubProbe(dx * 2, dy * 2, dz * 2);
        alerts |= SubProbe(-dx, -dy, -dz);
        alerts |= SubProbe(-dx * 2, -dy * 2, -dz * 2);
        rx = g_SubPlayer.right.vx;
        ry = g_SubPlayer.right.vy;
        rz = g_SubPlayer.right.vz;
        alerts |= SubProbe((dx + rx) / 2, (dy + ry) / 2, (dz + rz) / 2);
        alerts |= SubProbe((dx - rx) / 2, (dy - ry) / 2, (dz - rz) / 2);
        alerts |= SubProbe((-dx + rx) / 2, (-dy + ry) / 2, (-dz + rz) / 2);
        alerts |= SubProbe((-dx - rx) / 2, (-dy - ry) / 2, (-dz - rz) / 2);
        g_SubPlayer.alerts |= alerts;
    }
#endif
    {
        s32 i;
        u32 state;
        s32 value;
        s32 left;

        for (i = 0; i < SUB_TUBES; i++) {
            value = g_SubPlayer.tubes[i];
            state = (u32)value >> 16 << 16;
            switch (state) {
            case 0:
                value = g_SubTubeTime | SUB_TUBE_LOADING;
                break;
            case SUB_TUBE_LOADING:
                left = (value & SUB_TUBE_FRAMES) - 1;
                if (left <= 0) {
                    value = SUB_TUBE_READY;
                } else {
                    value = (left & SUB_TUBE_FRAMES) | state;
                }
                break;
            }
            g_SubPlayer.tubes[i] = value;
        }
    }
}

#ifdef RETAIL_JP
// The direction of the searchlight from its two angles.
void SubDirection(SVECTOR* rot, SVECTOR* dir) {
    SubSinCos* pitch = &SUB_SINCOS_PAIR(rot->vx);
    SubSinCos* yaw = &SUB_SINCOS_PAIR(rot->vy);
    s32 pitchCos = pitch->cosine;
    s32 x = pitchCos * yaw->sine;
    s16 yawCos = yaw->cosine;

    dir->vy = -pitch->sine;
    dir->vx = x >> 12;
    dir->vz = pitchCos * yawCos >> 12;
}

// Looks for a mine and the sea floor at one place near the submarine: x, y and z are the direction. With SubCellAt in
// place of its steps the code differs.
s32 SubProbe(s32 x, s32 y, s32 z) {
    s32 pos;
    s32 index;
    SubMapCell* cell;
    s32 alerts;

    x *= 64;
    y *= 64;
    z *= 64;
    pos = g_SubPlayer.pos.vx;
    x += pos;
    y += g_SubPlayer.pos.vy;
    pos = g_SubPlayer.pos.vz;
    z += pos;
    x >>= 12;
    y >>= 12;
    z >>= 12;
    x = (x + SUB_SEA_HALF) / SUB_CELL_SIZE;
    if (x < 0) {
        x = 0;
    }
    if (x > SUB_MAP_SIDE - 1) {
        x = SUB_MAP_SIDE - 1;
    }
    z = (SUB_SEA_HALF - z) / SUB_CELL_SIZE;
    if (z < 0) {
        z = 0;
    }
    if (z > SUB_MAP_SIDE - 1) {
        z = SUB_MAP_SIDE - 1;
    }
    index = z * SUB_MAP_SIDE + x;
    // Written as a sum, because the original has the number before the address of the table.
    cell = (SubMapCell*)(index * sizeof(SubMapCell) + (u32)g_SubMapCells);
    alerts = 0;
    if (cell->flags & SUB_CELL_MINE) {
        if (cell->flags & SUB_CELL_SONAR) {
            if (!(cell->flags & SUB_CELL_EXPLODING) && SUB_AT_MINE(y, cell)) {
                alerts = SUB_ALERT_MINE;
            }
        }
    }
    if (g_SubMapCells[index].floorY < y) {
        alerts |= SUB_ALERT_FLOOR_NEAR;
    }
    return alerts;
}

#else // it looks at all places at once, and also ahead

// A place around the submarine, and what the player is warned of when something is there.
typedef struct {
    /* 0x00 */ VECTOR dir;
    /* 0x10 */ s32 y;
    /* 0x14 */ s32 cell;
    /* 0x18 */ s32 alert;
    /* 0x1C */ s32 pad; // no code reads or writes it
} Probe;

typedef struct {
    /* 0x000 */ VECTOR pos;
    /* 0x010 */ SVECTOR right;
    /* 0x018 */ SVECTOR up;
    /* 0x020 */ SVECTOR dir;
    /* 0x028 */ s32 speed;
    /* 0x02C */ s32 alerts;
    /* 0x030 */ Probe near[12]; // 64 to 128 units away, on all sides
    /* 0x1B0 */ Probe far[6];   // in the direction of the way: 32 to 45 units away, then one step of the submarine
} ProbeWork;

#define PROBE_WORK ((ProbeWork*)PSX_SCRATCHPAD(0x000))

#define SET_DIR(probe, x, y, z)                                                                    \
    (probe).dir.vx = (x);                                                                          \
    (probe).dir.vy = (y);                                                                          \
    (probe).dir.vz = (z)

#define COPY_AXIS(to, from)                                                                        \
    a = WORD((from).vx);                                                                           \
    b = WORD((from).vz);                                                                           \
    WORD((to).vx) = a;                                                                             \
    WORD((to).vz) = b

// Takes the column or the row at the border for one outside of the map.
#define CLAMP_CELL(cell)                                                                           \
    low = cell;                                                                                    \
    if (cell < 0) {                                                                                \
        low = 0;                                                                                   \
    }                                                                                              \
    cell = low;                                                                                    \
    index = SUB_MAP_SIDE - 1;                                                                      \
    if (cell < SUB_MAP_SIDE) {                                                                     \
        index = cell;                                                                              \
    }                                                                                              \
    cell = index

// Looks for mines and the sea floor around the submarine, and for the floor and the border of the sea on its way.
void SubProbePlayer(void) {
    ProbeWork* work = PROBE_WORK;
    Probe* probe;
    SubMapCell* cell;
    s32 speed;
    s32 rate;
    s32 a, b;
    s32 x, z;
    s32 low;
    s32 index;
    s32 row;
    s32 dx, dy, dz;
    s32 nx, ny, nz;
    s32 sx, sy, sz;

    a = g_SubPlayer.pos.vx;
    b = g_SubPlayer.pos.vy;
    work->pos.vx = a;
    work->pos.vy = b;
    a = g_SubPlayer.pos.vz;
    work->pos.vz = a;
    COPY_AXIS(work->right, g_SubPlayer.right);
    COPY_AXIS(work->up, g_SubPlayer.up);
    COPY_AXIS(work->dir, g_SubPlayer.dir);
    speed = g_SubPlayer.speed;
    work->speed = speed;
    work->alerts = 0;

    sx = work->up.vx;
    sy = work->up.vy;
    sz = work->up.vz;
    dx = work->dir.vx;
    dy = work->dir.vy;
    dz = work->dir.vz;
    SET_DIR(work->near[0], dx + sx, dy + sy, dz + sz);
    SET_DIR(work->near[1], dx - sx, dy - sy, dz - sz);
    nx = -dx;
    ny = -dy;
    nz = -dz;
    SET_DIR(work->near[2], nx - sx, ny - sy, nz - sz);
    SET_DIR(work->near[3], nx + sx, ny + sy, nz + sz);
    SET_DIR(work->near[4], dx, dy, dz);
    SET_DIR(work->near[5], dx * 2, dy * 2, dz * 2);
    SET_DIR(work->near[6], nx, ny, nz);
    SET_DIR(work->near[7], nx * 2, ny * 2, nz * 2);
    sx = work->right.vx;
    sy = work->right.vy;
    sz = work->right.vz;
    SET_DIR(work->near[8], dx + sx, dy + sy, dz + sz);
    SET_DIR(work->near[9], dx - sx, dy - sy, dz - sz);
    SET_DIR(work->near[10], nx + sx, ny + sy, nz + sz);
    SET_DIR(work->near[11], nx - sx, ny - sy, nz - sz);
    if (speed >= 0) {
        SET_DIR(work->far[0], dx * 32, dy * 32, dz * 32);
        SET_DIR(work->far[1], (dx + sx) * 32, (dy + sy) * 32, (dz + sz) * 32);
        SET_DIR(work->far[2], (dx - sx) * 32, (dy - sy) * 32, (dz - sz) * 32);
    } else {
        // Astern the two at the sides change places: the right one is behind the left side.
        SET_DIR(work->far[0], -(dx * 32), -(dy * 32), -(dz * 32));
        SET_DIR(work->far[1], -((dx + sx) * 32), -((dy + sy) * 32), -((dz + sz) * 32));
        SET_DIR(work->far[2], -((dx - sx) * 32), -((dy - sy) * 32), -((dz - sz) * 32));
    }
    rate = g_SubPlayer.speed;
    SET_DIR(work->far[3], dx * rate >> 12, dy * rate >> 12, dz * rate >> 12);
    SET_DIR(work->far[4], (dx + sx) * rate >> 12, (dy + sy) * rate >> 12, (dz + sz) * rate >> 12);
    SET_DIR(work->far[5], (dx - sx) * rate >> 12, (dy - sy) * rate >> 12, (dz - sz) * rate >> 12);
    work->near[0].alert = work->near[1].alert = work->near[2].alert = work->near[3].alert = SUB_ALERT_MINE;
    work->near[4].alert = work->near[5].alert = work->near[6].alert = work->near[7].alert = work->near[8].alert =
        work->near[9].alert = work->near[10].alert = work->near[11].alert = SUB_ALERT_MINE | SUB_ALERT_FLOOR_NEAR;
    work->far[3].alert = work->far[0].alert = SUB_ALERT_AHEAD;
    work->far[4].alert = work->far[1].alert = SUB_ALERT_RIGHT;
    work->far[5].alert = work->far[2].alert = SUB_ALERT_LEFT;

    probe = work->near;
    do {
        x = (probe->dir.vx * 64 + work->pos.vx) >> 12;
        z = (probe->dir.vz * 64 + work->pos.vz) >> 12;
        x = (x + SUB_SEA_HALF) / SUB_CELL_SIZE;
        CLAMP_CELL(x);
        z = (SUB_SEA_HALF - z) / SUB_CELL_SIZE;
        CLAMP_CELL(z);
        probe->cell = z * SUB_MAP_SIDE + x;
        probe->y = (probe->dir.vy * 64 + work->pos.vy) >> 12;
        probe++;
    } while (probe <= &work->near[11]);

    probe = work->near;
    do {
        cell = &g_SubMapCells[probe->cell];
        if (cell->flags & SUB_CELL_MINE) {
            if (cell->flags & SUB_CELL_SONAR) {
                if (!(cell->flags & SUB_CELL_EXPLODING) && SUB_AT_MINE(probe->y, cell)) {
                    work->alerts |= probe->alert & SUB_ALERT_MINE;
                }
            }
        }
        if (g_SubMapCells[probe->cell].floorY < probe->y) {
            work->alerts |= probe->alert & SUB_ALERT_FLOOR_NEAR;
        }
        probe++;
    } while (probe <= &work->near[11]);

    probe = work->far;
    do {
        index = (probe->dir.vx + work->pos.vx) >> 12;
        row = (probe->dir.vz + work->pos.vz) >> 12;
        index = (index + SUB_SEA_HALF) / SUB_CELL_SIZE;
        if (index < 0) {
            work->alerts |= probe->alert;
            index = 0;
        }
        if (index >= SUB_MAP_SIDE) {
            work->alerts |= probe->alert;
            index = SUB_MAP_SIDE - 1;
        }
        row = (SUB_SEA_HALF - row) / SUB_CELL_SIZE;
        if (row < 0) {
            work->alerts |= probe->alert;
            row = 0;
        }
        if (row >= SUB_MAP_SIDE) {
            work->alerts |= probe->alert;
            row = SUB_MAP_SIDE - 1;
        }
        probe->cell = row * SUB_MAP_SIDE + index;
        probe->y = (probe->dir.vy + work->pos.vy) >> 12;
        if (g_SubMapCells[probe->cell].floorY < probe->y && g_SubMapCells[probe->cell].floorY < work->pos.vy >> 12) {
            work->alerts |= probe->alert;
        }
        probe++;
    } while (probe <= &work->far[5]);
    g_SubPlayer.alerts |= work->alerts;
}

#endif

// Draws a line from the sea floor, or from the column on it, up to the submarine of the player: a scale with a tick for
// every 64 units.
void SubDrawPlayerDepth(void) {
    OT_TYPE* ot;
    u8* prim;
    s16 z;
    s32 x;
    s32 y;
    s32 depth;
    s32 step;
    s32 xy;
    u32 corner;
    s32 flag;
    s32 otz;
    s32 far;

    prim = (u8*)g_SubPlayerDepthPrims[g_SubBuffer];
    ot = g_SubOt[g_SubBuffer];
    z = g_SubPlayer.pos.vz >> 12;
    gte_mtc2(z, 1);
    gte_mtc2(z, 3);
    gte_mtc2(z, 5);
    y = g_SubPlayer.pos.vy >> 12;
    depth = g_SubMapCells[g_SubPlayer.cell].topY;
    step = depth % SUB_DEPTH_TICK;
    if (depth - step < y) {
        step = depth - y;
    }
    x = g_SubPlayer.pos.vx >> 12;
    while (y < depth) {
        gte_mtc2((depth << 16) | (x & 0xFFFF), 0);
        depth -= step;
        step = depth - y;
        if (step > SUB_DEPTH_TICK) {
            step = SUB_DEPTH_TICK;
        }
        if (y >= depth) {
            depth = y;
        }
        corner = (depth << 16) | (x & 0xFFFF);
        gte_mtc2(corner, 2);
        gte_mtc2(corner, 4);
        gte_rtpt();
        if (depth != y) {
            OT_TYPE* entry;
            s32 color;

            color = ((depth / 4 << 8) & 0xFF00) | SUB_CODE_LINE_F3;
            WORD(((LINE_F3*)prim)->r0) = color;
            color = SUB_LINE_END;
            ((LINE_F3*)prim)->pad = color;
            gte_readflg(flag);
            if (flag >= 0) {
                gte_stline0(prim);
                gte_readsxy1(xy);
                WORD(((LINE_F3*)prim)->x1) = xy;
                xy = (((u32)xy >> 16) << 16) | (((s16)xy + 2) & 0xFFFF);
                WORD(((LINE_F3*)prim)->x2) = xy;
                gte_readsz12(otz, far);
                if (otz < far) {
                    far = otz;
                }
                far >>= 2;
                if (far >= SUB_OT_LENGTH) {
                    break;
                }
                entry = &ot[far];
                SUB_LINK(entry, prim, LINE_F3);
                prim += sizeof(LINE_F3);
            }
        } else {
            OT_TYPE* entry;

            WORD(((LINE_F2*)prim)->r0) = ((depth / 4 << 8) & 0xFF00) | SUB_CODE_LINE_F2;
            gte_readflg(flag);
            if (flag >= 0) {
                gte_stline01(prim);
                gte_readsz12(otz, far);
                if (otz < far) {
                    far = otz;
                }
                far >>= 2;
                if (far >= SUB_OT_LENGTH) {
                    break;
                }
                entry = &ot[far];
                SUB_LINK(entry, prim, LINE_F2);
                prim += sizeof(LINE_F2);
            }
        }
    }
}

// Puts the player at the start of the level and moves the camera from afar and once around to its place.
void SubStartPlayer(SubPlayerStart* start) {
    SubCamPreset* preset;
    s32 src;
    s32 dst;
    s32 x;
    s32 z;
    s32 i;
    s32 speed;

    g_SubPlayer.pos.vx = SUB_CELLS_TO_POS(start->pos.vx);
    g_SubPlayer.pos.vy = SUB_CELLS_TO_POS(start->pos.vy);
    g_SubPlayer.pos.vz = SUB_CELLS_TO_POS(start->pos.vz);
    g_SubPlayer.hp = start->hp;
    g_SubPlayer.heading.vx = g_SubPlayer.rot.vx = start->rot.vx;
    g_SubPlayer.heading.vy = g_SubPlayer.rot.vy = start->rot.vy;
    g_SubPlayer.heading.vz = g_SubPlayer.rot.vz = start->rot.vz;
    g_SubPlayer.lightRot.vy = start->rot.vy;
    g_SubPlayer.camera = start->camera;
    g_SubPlayer.farCamera = 0;

    // Unlike SubStartCameraPreset it does not take over preset->fixed.
    preset = &g_SubCamPresets[start->camera];
    g_SubPlayer.camRot.vx = preset->rot.vx;
    g_SubPlayer.camRot.vy = preset->rot.vy;
    g_SubPlayer.camRot.vz = preset->rot.vz;
    g_SubPlayer.camDist = preset->dist;
    g_SubPlayer.camMode = preset->mode;
    g_SubFov = preset->fov;
    g_SubTubeSide = preset->tubeSide;
    g_SubTubeUp = preset->tubeUp;
    g_SubSonarRange = preset->sonarRange;
    g_SubSonarWidth = preset->sonarWidth;
    g_SubSonarSpeed = preset->sonarSpeed;

    x = g_SubPlayer.pos.vx >> 12;
    z = g_SubPlayer.pos.vz >> 12;
    x = (x + SUB_SEA_HALF) / SUB_CELL_SIZE;
    z = (SUB_SEA_HALF - z) / SUB_CELL_SIZE;
    g_SubPlayer.cell = z * SUB_MAP_SIDE + x;
    g_SubPlayer.speed = g_SubSpeeds[g_SubPlayer.speedLevel];
    g_SubPlayer.model = &g_SubModels[start->model];

    dst = g_SubPlayer.camRot.vx;
    src = dst - 0x200;
    g_SubCamInterp.srcRot.vx = src;
    g_SubCamInterp.dstRot.vx = dst;
    g_SubCamInterp.diffRot.vx = 0x200;
    src = g_SubPlayer.camRot.vy;
    g_SubCamInterp.srcRot.vy = src;
    g_SubCamInterp.dstRot.vy = src;
    g_SubCamInterp.diffRot.vy = SUB_CIRCLE;
    src = g_SubPlayer.camRot.vz;
    g_SubCamInterp.srcRot.vz = src;
    g_SubCamInterp.dstRot.vz = src;
    g_SubCamInterp.diffRot.vz = 0;
    dst = g_SubPlayer.camDist;
    src = 0x800;
    g_SubCamInterp.srcDist = src;
    g_SubCamInterp.dstDist = dst;
    g_SubCamInterp.diffDist = dst - src;
    dst = g_SubFov;
    src = 0x800;
    g_SubCamInterp.srcFov = src;
    g_SubCamInterp.dstFov = dst;
    g_SubCamInterp.diffFov = dst - src;
    g_SubCamInterp.interpT = 0;
    g_SubCamInterp.interpStep = SUB_ONE / 128; // frames
    g_SubCamInterp.active = 1;

    speed = start->speed;
    for (i = 0; i < SUB_SPEEDS; i++) {
        g_SubSpeeds[i] = speed * g_SubSpeeds[i] / 16;
    }
#ifndef RETAIL_JP
    g_SubPlayer.alerts = 0;
    g_SubPlayer.lastTurn = SUB_TURN_RIGHT;
#endif
}

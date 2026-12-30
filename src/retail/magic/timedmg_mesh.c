//! PSYQ=3.3 CC1=2.6.3
#include "timedmg.h"
#include "effect_data.h"

typedef struct {
    SVECTOR point;
    DVECTOR screen;
} GridWork;

#define GRID_WORK ((GridWork*)PSX_SCRATCHPAD(0x000))

// The copy of the screen in the video memory
#define COPY_X 0x300
#define COPY_Y 0
#define COPY_TPAGE TPAGE(2, 0, COPY_X, COPY_Y) // 16 bit colours

// The place of the target on the screen, moved so far inwards that the whole disc stays in the picture
void MagicProjectClamped(SVECTOR* pos, DVECTOR* out) {
    s32 p;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(pos, (u32*)out, &p, &flag);

    if (out->vx < g_MagicRippleRadius) {
        out->vx = g_MagicRippleRadius;
    } else if (out->vx > VIEW_WIDTH - 1 - g_MagicRippleRadius) {
        out->vx = VIEW_WIDTH - 1 - g_MagicRippleRadius;
    }

    if (out->vy < g_MagicRippleRadius) {
        out->vy = g_MagicRippleRadius;
    } else if (out->vy > VIEW_HEIGHT - g_MagicRippleRadius) {
        out->vy = VIEW_HEIGHT - g_MagicRippleRadius;
    }
}

// Copies the screen around (x, y) to the texture page and draws the copy on the rippling disc. The mask under it is
// meant to black out the screen there.
void MagicDrawRippleMesh(s32 x, s32 y) {
    s32 i;
    s32 j;

    for (i = 0; i < RINGS; i++) {
        for (j = 0; j < SEGMENTS; j++) {
            g_MagicCells[i][j].prims[g_DbIndex].x0 = g_MagicCells[i][j].corners[0]->vx + x;
            g_MagicCells[i][j].prims[g_DbIndex].y0 = g_MagicCells[i][j].corners[0]->vy + y;
            g_MagicCells[i][j].prims[g_DbIndex].x1 = g_MagicCells[i][j].corners[1]->vx + x;
            g_MagicCells[i][j].prims[g_DbIndex].y1 = g_MagicCells[i][j].corners[1]->vy + y;
            g_MagicCells[i][j].prims[g_DbIndex].x2 = g_MagicCells[i][j].corners[2]->vx + x;
            g_MagicCells[i][j].prims[g_DbIndex].y2 = g_MagicCells[i][j].corners[2]->vy + y;
            g_MagicCells[i][j].prims[g_DbIndex].x3 = g_MagicCells[i][j].corners[3]->vx + x;
            g_MagicCells[i][j].prims[g_DbIndex].y3 = g_MagicCells[i][j].corners[3]->vy + y;
        }
    }
    // Original bug: the angle comes from j, which stays SEGMENTS, so all triangles of the mask are the first one.
    for (i = 0; i < SEGMENTS; i++) {
        g_MagicMask[g_DbIndex][i].x0 = x;
        g_MagicMask[g_DbIndex][i].y0 = y;
        g_MagicMask[g_DbIndex][i].x1 = ((rsin(j * SEGMENT_ANGLE) * g_MagicRippleRadius) >> 12) + x;
        g_MagicMask[g_DbIndex][i].y1 = ((rcos(j * SEGMENT_ANGLE) * g_MagicRippleRadius) >> 12) + y;
        g_MagicMask[g_DbIndex][i].x2 = ((rsin((j + 1) * SEGMENT_ANGLE) * g_MagicRippleRadius) >> 12) + x;
        g_MagicMask[g_DbIndex][i].y2 = ((rcos((j + 1) * SEGMENT_ANGLE) * g_MagicRippleRadius) >> 12) + y;
    }
    AddPrims(&g_CurrentDb->otFront[2], &g_MagicCells[0][0].prims[g_DbIndex],
             &g_MagicCells[RINGS - 1][SEGMENTS - 1].prims[g_DbIndex]);
    AddPrims(&g_CurrentDb->otFront[2], &g_MagicMask[g_DbIndex][0], &g_MagicMask[g_DbIndex][SEGMENTS - 1]);
    SET_MOVE_PRIM(&g_MagicScreenCopy[g_DbIndex]);
    g_MagicScreenCopy[g_DbIndex].fromX = x - g_MagicRippleRadius;
    g_MagicScreenCopy[g_DbIndex].fromY = y - g_MagicRippleRadius + (g_DbIndex ^ 1) * 240;
    AddPrim(&g_CurrentDb->otFront[2], &g_MagicScreenCopy[g_DbIndex]);
}

// Projects the points of the disc, all but its edge, which stays in place. "depthScale" is how deep its
// middle sinks in; "phase" and "amp" are the waves that run outwards over it.
void MagicUpdateRippleGrid(s32 depthScale, s32 phase, s32 amp) {
    s32 ox;
    s32 oy;
    s32 p;
    s32 flag;
    SVECTOR* in = &GRID_WORK->point;
    DVECTOR* out = &GRID_WORK->screen;
    s32 ring;
    s32 seg;
    s32 r;
    s32 angle;
    s32 scale;

    g_MagicGridMat.t[2] = ReadGeomScreen() * 4;
    ReadGeomOffset(&ox, &oy);
    SetRotMatrix(&g_MagicGridMat);
    SetTransMatrix(&g_MagicGridMat);

    for (ring = 0; ring < RINGS; ring++) {
        r = (ring * g_MagicRippleRadius) / RINGS;
        for (seg = 0; seg < SEGMENTS; seg++) {
            angle = seg * SEGMENT_ANGLE;
            in->vx = (r * rsin(angle)) >> 12;
            in->vy = (r * rcos(angle)) >> 12;
            in->vz = (depthScale * g_MagicGridDepths[ring][seg]) >> 12;
            RotTransPers(in, (u32*)out, &p, &flag);
            if (amp != 0) {
                out->vx -= ox;
                out->vy -= oy;
                scale = ((rsin(SquareRoot0(out->vx * out->vx + out->vy * out->vy) * 100 + phase) * amp) >> 12) + 0x1000;
                out->vx = ((out->vx * scale) >> 12) + ox;
                out->vy = ((out->vy * scale) >> 12) + oy;
            }
            g_MagicGridPts[ring][seg].vx = out->vx - ox;
            g_MagicGridPts[ring][seg].vy = out->vy - oy;
        }
    }
}

// A disc of 16 rings that sinks towards its centre, and the primitives that show the copied screen on it.
void MagicInitRippleMesh(void) {
    TimeDmgCell* cell;
    s32 radius;
    s32 depth;
    s32 angle;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < RINGS + 1; i++) {
        radius = i * g_MagicRippleRadius / RINGS;
        depth = ((g_MagicRippleRadius - radius) << 12) / g_MagicRippleRadius;
        depth = (depth * depth) >> 12;
        for (j = 0; j < SEGMENTS; j++) {
            angle = j * SEGMENT_ANGLE;
            g_MagicGridPts[i][j].vx = (radius * rsin(angle)) >> 12;
            g_MagicGridPts[i][j].vy = (radius * rcos(angle)) >> 12;
            g_MagicGridDepths[i][j] = depth;
        }
    }
    for (i = 0; i < RINGS; i++) {
        for (j = 0; j < SEGMENTS; j++) {
            cell = &g_MagicCells[i][j];
            cell->corners[0] = &g_MagicGridPts[i][j];
            cell->corners[1] = &g_MagicGridPts[i][(j + 1) % SEGMENTS];
            cell->corners[2] = &g_MagicGridPts[i + 1][j];
            cell->corners[3] = &g_MagicGridPts[i + 1][(j + 1) % SEGMENTS];
            for (k = 0; k < 2; k++) {
                SetPolyFT4(&cell->prims[k]);
                cell->prims[k].u0 = cell->corners[0]->vx + g_MagicRippleRadius;
                cell->prims[k].v0 = cell->corners[0]->vy + g_MagicRippleRadius;
                cell->prims[k].u1 = cell->corners[1]->vx + g_MagicRippleRadius;
                cell->prims[k].v1 = cell->corners[1]->vy + g_MagicRippleRadius;
                cell->prims[k].u2 = cell->corners[2]->vx + g_MagicRippleRadius;
                cell->prims[k].v2 = cell->corners[2]->vy + g_MagicRippleRadius;
                cell->prims[k].u3 = cell->corners[3]->vx + g_MagicRippleRadius;
                cell->prims[k].v3 = cell->corners[3]->vy + g_MagicRippleRadius;
                cell->prims[k].r0 = cell->prims[k].g0 = cell->prims[k].b0 = 0x80;
                cell->prims[k].tpage = COPY_TPAGE;
                if (i != 0 || j != 0) {
                    CatPrim(&cell[-1].prims[k], &cell->prims[k]);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < SEGMENTS; j++) {
            SetPolyF3(&g_MagicMask[i][j]);
            g_MagicMask[i][j].r0 = g_MagicMask[i][j].g0 = g_MagicMask[i][j].b0 = 0;
            if (j != 0) {
                CatPrim(&g_MagicMask[i][j - 1], &g_MagicMask[i][j]);
            }
        }
        SET_MOVE_PRIM(&g_MagicScreenCopy[i]);
        g_MagicScreenCopy[i].to.x = COPY_X;
        g_MagicScreenCopy[i].to.y = COPY_Y;
        g_MagicScreenCopy[i].to.w = g_MagicScreenCopy[i].to.h = g_MagicCopySize + 1;
    }
}

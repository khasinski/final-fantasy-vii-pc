//! PSYQ=3.3
#include "condor.h"
#include <inline_c.h>

// Draws the box behind the units that the player chooses from.
void CondorDrawChoiceBox(OT_TYPE* ot, s32 bufIdx) {
    SVECTOR rot;
    SVECTOR pos;
    VECTOR scale;
    MATRIX mat;
    s32 flag;
    s32 p;
    s32 otz;
    CondorBuffer* buf;
    CondorChoiceBox* box;
    POLY_F4* poly;

    setVector(&rot, 0, 0, 0);
    setVector(&pos, g_CondorBoxX - CONDOR_MIDDLE_X, g_CondorBoxY - CONDOR_MIDDLE_Y, 0);
    setVector(&scale, g_CondorScreenDist, g_CondorScreenDist, g_CondorScreenDist);

    PushMatrix();
    buf = g_CondorDrawBuf;

    buf->choiceBox.verts[0].vx = buf->choiceBox.verts[2].vx = -32;
    buf->choiceBox.verts[1].vx = buf->choiceBox.verts[3].vx = g_CondorBoxW * 2;
    buf->choiceBox.verts[0].vy = buf->choiceBox.verts[1].vy = -8;
    buf->choiceBox.verts[2].vy = buf->choiceBox.verts[3].vy = g_CondorBoxH * 2;
    buf->choiceBox.verts[0].vz = buf->choiceBox.verts[1].vz = buf->choiceBox.verts[2].vz = buf->choiceBox.verts[3].vz =
        g_CondorScreenDist * 2;

    RotMatrix(&rot, &mat);
    ScaleMatrix(&mat, &scale);
    RotTrans(&pos, (VECTOR*)mat.t, &flag);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    box = &buf->choiceBox;
    poly = &box->poly[bufIdx];
    RotAverageNclip4(&buf->choiceBox.verts[0], &buf->choiceBox.verts[1], &buf->choiceBox.verts[2],
                     &buf->choiceBox.verts[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                     &p, &otz, &flag);
    AddPrim(&ot[otz], poly);
    AddPrim(&ot[otz], &box->drMode);
    PopMatrix();
}

// The scratchpad while the triangles of a unit are drawn.
typedef struct {
    /* 0x0 */ OT_TYPE* ot;
    /* 0x4 */ s32 winding; // above 0 for a triangle that faces the screen
    /* 0x8 */ s32 depth;
} CondorDrawScratch;

#define CONDOR_SCRATCH ((CondorDrawScratch*)getScratchAddr(0))

// Moves a matrix to an offset from the current one, and makes it the current one.
static inline void CondorUseMatrix(MATRIX* matrix, SVECTOR* offset, s32* flag) {
    gte_ldv0(offset);
    gte_rt();
    gte_stlvnl(matrix->t);
    gte_stflg(flag);
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
}

// Leans a unit with the ground, then turns it.
static inline void CondorPoseUnit(CondorUnit* unit, MATRIX* body, MATRIX* turn, SVECTOR* angle, s32* flag) {
    angle->vy = unit->aimDir;
    RotMatrix(&unit->angle, body);
    CondorUseMatrix(body, &unit->view, flag);
    RotMatrix(angle, turn);
    MulRotMatrix(turn);
    ScaleMatrix(turn, &unit->scale);
}

// Gives the depth of the last triangle that it drew.
static inline s32 CondorDrawUnitMesh(CondorUnitMesh* mesh, OT_TYPE* ot, s32 bufIdx) {
    CondorUnitTri* tri;
    POLY_G3* poly;
    u8 count;
    s32 i;
    CondorDrawScratch* scratch;

    scratch = CONDOR_SCRATCH;
    tri = mesh->tris;
    scratch->ot = ot;
    count = mesh->triCount;
    for (i = 0; i < count; i++, tri++) {
        poly = &tri->polys[bufIdx];
        gte_ldv3(&tri->verts[0], &tri->verts[1], &tri->verts[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&scratch->winding);
        if (scratch->winding > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_avsz3();
            gte_stotz(&scratch->depth);
            addPrim(scratch->ot + scratch->depth, poly);
        }
    }
    return scratch->depth;
}

static inline void CondorDrawFxMesh(CondorFxMesh* mesh, OT_TYPE* ot, s32 bufIdx) {
    CondorFxTri* tri;
    POLY_GT3* poly;
    u8 count;
    s32 i;
    s32 p;
    s32 otz;
    s32 flag;

    tri = mesh->tris;
    count = mesh->triCount;
    for (i = 0; i < count; i++, tri++) {
        poly = &tri->polys[bufIdx];
        if (RotAverageNclip3(&tri->verts[0], &tri->verts[1], &tri->verts[2], (s32*)&poly->x0, (s32*)&poly->x1,
                             (s32*)&poly->x2, &p, &otz, &flag) > 0) {
            AddPrim(ot + otz, poly);
        }
    }
}

// Draws the units that the camera sees, what they throw, and the marks beside them.
void CondorDrawUnits(OT_TYPE* ot, s32 bufIdx) {
    MATRIX body;
    MATRIX turn;
    SVECTOR angle;
    SVECTOR offset;
    SVECTOR center; // not used, only CondorDrawRing needs it
    s32 flag;
    MATRIX* bodyMatrix;
    MATRIX* turnMatrix;
    MATRIX view[1]; // the original has a pointer that it never sets
    CondorUnit* unit;
    s16 i;

    PushMatrix();
    bodyMatrix = &body;
    turnMatrix = &turn;
    setVector(&g_CondorViewAngle, 0, 0, 0);
    setVector(&g_CondorModelAngle, 0, 0, 0);
    setVector(&g_CondorBgTrans, 0, 0, 0);
    setVector(&angle, 0, 0, 0);
    setVector(&offset, 0, 0, 0);
    RotMatrix(&g_CondorViewAngle, view);
    TransMatrix(view, &g_CondorBgTrans);
    SetRotMatrix(view);
    SetTransMatrix(view);
    for (i = 0, unit = g_CondorUnits; i < CONDOR_FIGHTERS; i++, unit++) {
        if (unit->flags != 0 && g_CondorDrawnCamY + CONDOR_SCREEN_HEIGHT >= unit->pos.vy &&
            unit->pos.vy >= g_CondorDrawnCamY && g_CondorDrawnCamX + CONDOR_SCREEN_WIDTH >= unit->pos.vx &&
            unit->pos.vx >= g_CondorCamX) {
            PushMatrix();
            CondorPoseUnit(unit, bodyMatrix, turnMatrix, &angle, &flag);
            CondorUseMatrix(turnMatrix, &offset, &flag);
            if (unit->deadTimer != 0 && g_CondorDyingIdx == i) {
                CondorDrawFxMesh(&g_CondorFxMeshes[CONDOR_FX_DYING], ot, bufIdx);
            } else {
                CondorDrawUnitMesh(&g_CondorUnitMeshes[i], ot, bufIdx);
            }
            PopMatrix();
        }
    }
    for (i = CONDOR_FIGHTERS; i < CONDOR_RING; i++) {
        unit = &g_CondorUnits[i];
        if (unit->flags != 0) {
            PushMatrix();
            CondorPoseUnit(unit, bodyMatrix, turnMatrix, &angle, &flag);
            CondorUseMatrix(turnMatrix, &offset, &flag);
            CondorDrawUnitMesh(&g_CondorUnitMeshes[i], ot, bufIdx);
            PopMatrix();
        }
    }
    for (i = CONDOR_LANDING_MARK; i < CONDOR_UNITS; i++) {
        unit = &g_CondorUnits[i];
        if (unit->flags != 0) {
            PushMatrix();
            CondorPoseUnit(unit, bodyMatrix, turnMatrix, &angle, &flag);
            CondorUseMatrix(turnMatrix, &offset, &flag);
            switch (i) {
            case CONDOR_PATH_MARK:
                CondorDrawFxMesh(&g_CondorFxMeshes[CONDOR_FX_PATH], ot, bufIdx);
                break;
            case CONDOR_LANDING_MARK:
                CondorDrawFxMesh(&g_CondorFxMeshes[CONDOR_FX_LANDING], ot, bufIdx);
                break;
            default:
                CondorDrawUnitMesh(&g_CondorUnitMeshes[i], ot, bufIdx);
                break;
            }
            PopMatrix();
        }
    }
    if (g_CondorSubMode == CONDOR_MODE_CHOICE) {
        CondorDrawChoiceBox(ot, bufIdx);
    }
    PopMatrix();
}

enum CondorMatchup { CONDOR_BEATS = 1, CONDOR_LOSES_TO = 2 }; // 0 for an enemy that is not shown

// Draws the ring of the kinds of units, and the units that go with the explanation of the kind in
// front.
void CondorDrawRing(OT_TYPE* ot, s32 bufIdx) {
    MATRIX body;
    MATRIX turn;
    SVECTOR angle;
    SVECTOR offset;
    SVECTOR center;
    // For the attacker, the defender and the shooter: how it does against the barbarian, the beast and the wyvern, and
    // the place where that enemy is shown.
    s16 spots[] = {
        CONDOR_LOSES_TO, 34, 21, CONDOR_BEATS,    12, 21, 0,               0,  0,
        CONDOR_BEATS,    12, 21, 0,               0,  0,  CONDOR_LOSES_TO, 34, 24,
        0,               0,  0,  CONDOR_LOSES_TO, 34, 21, CONDOR_BEATS,    12, 24,
    };
    s32 flag;
    MATRIX* bodyMatrix;
    MATRIX* turnMatrix;
    MATRIX view[1]; // the original has a pointer that it never sets
    CondorUnit* unit;
    POLY_FT4* poly;
    s16 i;
    s32 set;
    s32 spot;
    u32 depth;

    if (g_CondorSubMode == CONDOR_MODE_RING) {
        PushMatrix();
        setVector(&g_CondorViewAngle, 0, 0, 0);
        setVector(&g_CondorModelAngle, 0, 0, 0);
        setVector(&g_CondorBgTrans, 0, 0, 0);
        setVector(&angle, 0, 0, 0);
        setVector(&offset, 0, 0, 0);
        RotMatrix(&g_CondorViewAngle, view);
        TransMatrix(view, &g_CondorBgTrans);
        SetRotMatrix(view);
        SetTransMatrix(view);
        setVector(&center, 0, 0, g_CondorRingCenter.vz);
        PushMatrix();
        RotMatrix(&g_CondorRingAngle, g_CondorRingMatrix);
        ScaleMatrix(g_CondorRingMatrix, &g_CondorRingScale);
        bodyMatrix = &body;
        turnMatrix = &turn;
        // CondorUseMatrix gives other code here.
        gte_ldv0(&center);
        gte_rt();
        gte_stlvnl(g_CondorRingMatrix->t);
        gte_stflg(&flag);
        gte_SetRotMatrix(g_CondorRingMatrix);
        gte_SetTransMatrix(g_CondorRingMatrix);
        for (i = CONDOR_RING; i < CONDOR_RING_END; i++) {
            unit = &g_CondorUnits[i];
            if (unit->flags != 0) {
                PushMatrix();
                CondorPoseUnit(unit, bodyMatrix, turnMatrix, &angle, &flag);
                CondorUseMatrix(turnMatrix, &offset, &flag);
                depth = CondorDrawUnitMesh(&g_CondorUnitMeshes[i], ot, bufIdx);
                if (g_CondorRingDepth < depth) {
                    g_CondorRingDepth = depth;
                }
                PopMatrix();
            }
        }
        PopMatrix();
        set = 0;
        if (g_CondorRingInfo != 0) {
            for (i = CONDOR_RING_MARKS; i < CONDOR_RING_MARKS + 3; i++) {
                unit = &g_CondorUnits[i];
                spot = (g_CondorRingInfo - 1) * 9 + set * 3;
                set++;
                if (unit->flags != 0 && spots[spot] != 0) {
                    unit->view.vx = spots[spot + 1];
                    unit->view.vy = spots[spot + 2];
                    PushMatrix();
                    CondorPoseUnit(unit, bodyMatrix, turnMatrix, &angle, &flag);
                    CondorUseMatrix(turnMatrix, &offset, &flag);
                    CondorDrawUnitMesh(&g_CondorUnitMeshes[i], ot, bufIdx);
                    PopMatrix();
                }
            }
        }
        PopMatrix();
        poly = &g_CondorDrawBuf->ringPoly;
        setUVWH(poly, 0, 48, 95, 63);
        setXYWH(poly, 160, 136, 95, 63);
        AddPrim(g_CondorDrawBuf->ot, poly);
    }
}

// The edge of the part of the map where soldiers can be placed fades from red to nothing.
void CondorDrawDeployLine(void) {
    if (g_CondorDeployLineLight != 0) {
        g_CondorDeployLineLight -= 2;
        g_CondorDrawBuf->deployLine.x0 = -CONDOR_VIEW_X;
        g_CondorDrawBuf->deployLine.x1 = CONDOR_MAP_WIDTH;
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
            g_CondorDrawBuf->deployLine.y0 = g_CondorDrawBuf->deployLine.y1 = CONDOR_PLACING_LINE_Y - CONDOR_VIEW_Y - 2;
        } else {
            g_CondorDrawBuf->deployLine.y0 = g_CondorDrawBuf->deployLine.y1 = g_CondorDeployLineY - CONDOR_VIEW_Y - 2;
        }
        g_CondorDrawBuf->deployLine.r0 = g_CondorDeployLineLight;
        g_CondorDrawBuf->deployLine.g0 = 0;
        g_CondorDrawBuf->deployLine.b0 = 0;
        AddPrim(&g_CondorDrawBuf->ot[CONDOR_OT_SIZE - 2], &g_CondorDrawBuf->deployLine);
        SetDrawMode(&g_CondorDrawBuf->deployLineMode, 0, 0, GetTPage(0, 1, CONDOR_FX_VRAM_X, 0), NULL);
        AddPrim(&g_CondorDrawBuf->ot[CONDOR_OT_SIZE - 2], &g_CondorDrawBuf->deployLineMode);
    }
}

#define CONDOR_PROJECT_TRI(tri, poly)                                                              \
    RotAverageNclip3(&(tri)->verts[0], &(tri)->verts[1], &(tri)->verts[2], (s32*)&(poly)->x0,     \
                     (s32*)&(poly)->x1, (s32*)&(poly)->x2, &p, &otz, &flag)

// Shows the triangles of the ground to the programmers, with the one under the current unit and
// its neighbors.
void CondorDrawNavDebug(OT_TYPE* ot, s32 bufIdx) {
    LINE_F4* line;
    CondorNavTri* tri;
    s32 i;
    s32 p;
    s32 otz;
    s32 flag;
    CondorBuffer* buf;
    POLY_F3* poly;

    line = g_CondorNav.lines[bufIdx];
    tri = g_CondorNav.tris;
    for (i = 0; i < g_CondorNavTriCount; i++, tri++, line++) {
        if (RotAverageNclip4(&tri->verts[0], &tri->verts[1], &tri->verts[2], &tri->verts[0], (s32*)&line->x0,
                             (s32*)&line->x1, (s32*)&line->x2, (s32*)&line->x3, &p, &otz, &flag) > 0) {
            if (otz > 0 && otz < CONDOR_OT_SIZE) {
                AddPrim(ot, line);
            }
        }
    }
    if (g_CondorDebugTriIdx != -1) {
        tri = &g_CondorNav.tris[g_CondorDebugTriIdx];
        buf = g_CondorDrawBuf;
        poly = &buf->debugPolys[0];
        CONDOR_PROJECT_TRI(tri, poly);
        AddPrim(ot, poly);
        poly = &buf->debugPolys[1];
        if (g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[0] != -1) {
            tri = &g_CondorNav.tris[g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[0]];
            CONDOR_PROJECT_TRI(tri, poly);
            AddPrim(ot, poly);
        }
        poly = &buf->debugPolys[2];
        if (g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[1] != -1) {
            tri = &g_CondorNav.tris[g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[1]];
            CONDOR_PROJECT_TRI(tri, poly);
            AddPrim(ot, poly);
        }
        poly = &buf->debugPolys[3];
        if (g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[2] != -1) {
            tri = &g_CondorNav.tris[g_CondorNav.tris[g_CondorDebugTriIdx].neighbors[2]];
            CONDOR_PROJECT_TRI(tri, poly);
            AddPrim(ot, poly);
        }
    }
}

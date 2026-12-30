//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "prims.h"
#include "yaw.h"
#include <gtemac.h>
#include <inline_o.h>
#include <libgpu.h>

// The start and the end of the X, the Z and the Y axis.
SVECTOR g_SnowAxisVerts[6] = {{-32, 0, 0}, {32, 0, 0}, {0, 0, 32}, {0, 0, -64}, {0, 0, 0}, {0, -96, 0}};
CVECTOR g_SnowAxisColors[3] = {{0, 0, 240}, {240, 0, 0}, {240, 0, 0}};

// Nothing calls these two functions.
void SnowDrawDebugAxes(MATRIX* mat) {
    SVECTOR v;
    s32 otz;
    LINE_F2* line;
    SVECTOR* src;
    s32 i;

    gte_SetRotMatrix(mat);
    gte_SetTransMatrix(mat);

    line = (LINE_F2*)g_SnowPrim;
    src = g_SnowAxisVerts;
    for (i = 0; i < 3; i++, line++) {
        setLineF2(line);
        line->r0 = g_SnowAxisColors[i].r;
        line->g0 = g_SnowAxisColors[i].g;
        line->b0 = g_SnowAxisColors[i].b;

        v.vx = src->vx;
        v.vy = src->vy;
        v.vz = src->vz;
        src++;
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy2(&line->x0);
        gte_stszotz(&otz);

        v.vx = src->vx;
        v.vy = src->vy;
        v.vz = src->vz;
        src++;
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy2(&line->x1);
        gte_stszotz(&otz);

        addPrim(g_SnowOt, line);
    }

    g_SnowPrim = (u8*)line;
}

void SnowDrawDebugTri(SnowWork* work, SVECTOR* verts) {
    SnowCourse* course;
    u16* sc;
    s32 yaw;
    s16 sinVal;
    s16 cosVal;
    SnowPoint* point;
    MATRIX* mat;
    SnowShadedTriangle* prim;

    work->words[0].value = g_SnowSegment;
    course = g_SnowCourse;
    yaw = course->headings[work->words[0].value];
    sc = g_SnowSinCos[yaw & 0xFFF];
    sinVal = sc[SNOW_SIN];
    cosVal = sc[SNOW_COS];

    work->matrix.m[1][1] = 0x1000;
    work->matrix.m[0][1] = 0;
    work->matrix.m[1][0] = 0;
    work->matrix.m[1][2] = 0;
    work->matrix.m[2][1] = 0;
    work->matrix.m[0][2] = sinVal;
    work->matrix.m[2][0] = -sinVal;
    work->matrix.m[0][0] = cosVal;
    work->matrix.m[2][2] = cosVal;

    point = &course->points[work->words[0].value];
    work->matrix.t[0] = point->x - g_SnowViewOrigin.x;
    work->matrix.t[1] = point->y - g_SnowViewOrigin.y;
    work->matrix.t[2] = point->z - g_SnowViewOrigin.z;

    mat = &work->matrix;
    gte_CompMatrix(&g_SnowCamMat, mat, &work->matrix);

    gte_SetRotMatrix(mat);
    gte_SetTransMatrix(mat);

    prim = (SnowShadedTriangle*)g_SnowPrim;
    SNOW_SET_TAG(prim, 6);
    prim->points[0].colorCode = 0x30F08080;
    prim->points[1].colorCode = 0x0080F080;
    prim->points[2].colorCode = 0x008080F0;

    gte_ldv3(&verts[0], &verts[1], &verts[2]);
    gte_rtpt();
    gte_stsxy3(&prim->points[0].xy, &prim->points[1].xy, &prim->points[2].xy);

    AddPrim(&g_SnowOt[1], prim);
    g_SnowPrim = (u8*)(prim + 1);
}

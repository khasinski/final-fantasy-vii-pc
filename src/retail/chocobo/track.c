//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <game.h>
#include <libgte.h>
#include <inline_c.h>
#include "chocobo_retail.h"

// No code of any release reads these four bytes, so the type is a guess. They stand where the constants of this file
// belong: between those of load.c and racer.c. A local variable with these values could have left them.
const s16 g_ChocoboUnusedRodata[2] = {0, 2};

// Draws the triangles of the backdrop that face the camera.
void ChocoboDrawBackdrop(void) {
    ChocoboBackdropTri* tri;
    POLY_G3* p;
    s32 flag;
    s32 depth[3]; // Not used, but the stack frame has room for it, as in ChocoboDrawCourseTri.
    s32 area;
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < g_ChocoboTrack->backdropCount; i++) {
        tri = &TRACK_PART(ChocoboBackdropTri, backdrop)[i];
        gte_ldv3c(tri->v);
        gte_rtpt();
        p = &g_ChocoboCurBuf->backdropPrims[n];
        *(u32*)&p->r0 = tri->rgb[0];
        setPolyG3(p);
        gte_readflg(flag);
        if (flag < 0) {
            continue;
        }
        gte_nclip();
        *(u32*)&p->r1 = tri->rgb[1];
        *(u32*)&p->r2 = tri->rgb[2];
        gte_stopz(&area);
        if (area < 0) {
            continue;
        }
        if (n >= CHOCOBO_BACKDROP_PRIMS - 1) {
            return;
        }
        gte_stsxy3_g3(p);
        addPrim(&g_ChocoboCurBuf->backdropOt[1], p);
        n++;
    }
}

// Draws the visible part of the course, which can pass the start line.
void ChocoboDrawTrackSegments(void) {
    s32 count;
    s32 start;
    s32 end;

    count = g_ChocoboTrack->count;
    start = (g_ChocoboFirstVisibleSegment + count) % count;
    end = (g_ChocoboLastVisibleSegment + count) % count;
    g_ChocoboPrimCount = 0;
    if (end < start) {
        ChocoboDrawTrackSegmentRange(0, end);
        ChocoboDrawTrackSegmentRange(start, count);
    } else {
        ChocoboDrawTrackSegmentRange(start, end);
    }
}

enum ChocoboCourseCommand { COURSE_TRIANGLE = 0, COURSE_QUAD = 1, COURSE_SPRITE = 33 };
#define COURSE_END 0xFFFFFFFF

// A colour is put together from two vertices, or for r2 of a quad from a vertex and the top byte of color3.
typedef union {
    struct {
        u16 rg;
        u8 b;
        u8 pad;
    } channels;
    u32 word;
} ChocoboCourseColor;

typedef union {
    DVECTOR pos;
    s32 word;
} ChocoboScreenPos;

static inline s32 Max3(s32 a, s32 b, s32 c) {
    if (a < b) {
        a = b;
    }
    if (a < c) {
        a = c;
    }
    return a;
}

static inline s32 Max4(s32 a, s32 b, s32 c, s32 d) {
    if (a < b) {
        a = b;
    }
    if (a < c) {
        a = c;
    }
    if (a < d) {
        a = d;
    }
    return a;
}

// Each of the three functions adds one primitive at the index and returns the number of used entries.
static inline s32 ChocoboDrawCourseTri(s32 id, s32 index, s32 cull) {
    s32 depth[3];
    s32 area;
    ChocoboCourseTri* tri = &TRACK_PART(ChocoboCourseTri, triangles)[id];
    POLY_G3* p;
    ChocoboCourseColor color;
    s32 flag, z;

    gte_ldv3c(tri->vertex);
    gte_rtpt();
    color.channels.rg = tri->vertex[0].color;
    color.channels.b = tri->vertex[1].color;
    p = &g_ChocoboCurBuf->prims[index].g3;
    *(u32*)&p->r1 = color.word;
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_nclip();
    *(u32*)&p->r0 = tri->color;
    gte_stopz(&area);
    if (cull && area <= 0) {
        return 0;
    }
    gte_stsz3c(depth);
    setlen(p, 6);
    gte_stsxy3_g3(p);
    z = Max3(depth[0], depth[1], depth[2]);
    z /= 4;
    // The colour of r1 once more, which is overwritten at once: the instructions are there.
    color.channels.rg = tri->vertex[0].color;
    color.channels.b = tri->vertex[1].color;
    color.channels.rg = tri->vertex[2].color;
    color.channels.b = tri->vertex[1].color >> 8;
    *(u32*)&p->r2 = color.word;
    addPrim(&g_ChocoboCurBuf->ot[z], p);
    return 1;
}

static inline s32 ChocoboDrawCourseQuad(s32 id, s32 index, s32 cull) {
    s32 depth[4];
    s32 area;
    ChocoboCourseQuad* quad = &TRACK_PART(ChocoboCourseQuad, quads)[id];
    POLY_G4* p;
    ChocoboCourseColor color;
    s32 flag, z;

    gte_ldv3c(quad->vertex);
    gte_rtpt();
    p = &g_ChocoboCurBuf->prims[index].g4;
    *(u32*)&p->r0 = quad->color0;
    setlen(p, 8);
    gte_nop();
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_nclip();
    *(u32*)&p->r3 = quad->color3;
    gte_stopz(&area);
    if (cull && area < 0) {
        return 0;
    }
    gte_stsxy3_g3(p);
    gte_ldv0(&quad->vertex[3]);
    gte_rtps();
    color.channels.b = quad->vertex[1].color >> 8;
    color.channels.rg = quad->vertex[2].color;
    *(u32*)&p->r1 = color.word;
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_stsxy(&p->x3);
    gte_stsz4c(depth);
    z = Max4(depth[0], depth[1], depth[2], depth[3]);
    z /= 4;
    color.channels.rg = quad->vertex[3].color;
    color.channels.b = quad->color3 >> 24;
    *(u32*)&p->r2 = color.word;
    addPrim(&g_ChocoboCurBuf->ot[z], p);
    return 1;
}

static inline s32 ChocoboDrawCourseSprite(ChocoboCourseSprite* source, s32 index) {
    ChocoboCourseSprite sprite;
    s32 z;
    ChocoboScreenPos top, bottom, right;
    s32 flag, width;
    POLY_FT4* p;

    sprite = *source;
    gte_ldv0(&sprite);
    gte_rtps();
    p = &g_ChocoboCurBuf->prims[index].ft4;
    gte_readflg(flag);
    if (flag < 0) {
        return 0;
    }
    gte_stszotz(&z);
    // Too far away for the ordering table.
    if (z > 4000) {
        return 0;
    }
    gte_stsxy(&top.word);
    if (top.pos.vx < -20 || top.pos.vy < -20 || top.pos.vx > 350 || top.pos.vy > 270) {
        return 0;
    }
    width = sprite.width * CHOCOBO_SCREEN_DISTANCE / z;
    top.pos.vx -= width / 2;
    p->x0 = top.pos.vx;
    right.pos.vx = p->x0 + width;
    p->y0 = top.pos.vy;
    p->x1 = right.pos.vx;
    p->y1 = top.pos.vy;
    p->x2 = top.pos.vx;
    p->x3 = right.pos.vx;
    sprite.y -= sprite.height * 4;
    gte_ldv0(&sprite);
    gte_rtps();
    *(u16*)&p->u0 = sprite.uv0;
    *(u16*)&p->u1 = sprite.uv1;
    gte_stsxy(&bottom.word);
    p->y2 = p->y3 = bottom.pos.vy;
    *(u16*)&p->u2 = sprite.uv2;
    *(u16*)&p->u3 = sprite.uv3;
    *(u32*)&p->r0 = GREY_PRIM(PRIM_FT4_SEMI);
    p->clut = sprite.clut;
    p->tpage = sprite.tpage;
    setlen(p, 9);
    addPrim(&g_ChocoboCurBuf->ot[z], p);
    return 1;
}

// The command list holds an index (low half) and a type (byte 2) for each primitive. The sign bit marks the first one
// of a segment. Two errors of the game: already the first command moves on to the surface of the next segment, and
// segments without primitives have no command, so they are not counted and the range ends too late.
void ChocoboDrawTrackSegmentRange(s32 start, s32 end) {
    s32 count, cull;
    s32 index = g_ChocoboPrimCount;
    u32* cursor = &TRACK_PART(u32, commands)[TRACK_PART(s16, commandOffsets)[start]];
    u32 command;

    count = end - start;
    while ((command = *cursor) != COURSE_END) {
        if ((s32)command < 0) {
            if (--count < 0) {
                break;
            }
            cull = g_ChocoboSegments[++start].surface & SURFACE_CULL_BACK;
        }
        switch ((u8)(command >> 16)) {
        case COURSE_TRIANGLE:
            index += ChocoboDrawCourseTri((s16)command, index, cull);
            break;
        case COURSE_QUAD:
            index += ChocoboDrawCourseQuad((s16)command, index, cull);
            break;
        case COURSE_SPRITE:
            index += ChocoboDrawCourseSprite(&TRACK_PART(ChocoboCourseSprite, sprites)[(s16)command], index);
            break;
        }
        cursor++;
        if (index >= CHOCOBO_PRIMS - 5) {
            break;
        }
    }
    g_ChocoboPrimCount = index;
}

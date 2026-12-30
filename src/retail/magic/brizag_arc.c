//! PSYQ=3.3 CC1=2.6.3
#include "brizag_arc.h"
#include "effect_prims.h"
#include <inline_c.h>

// An edge of the ring, from the last corner to the next one.
typedef struct {
    SVECTOR from;
    SVECTOR to;
} MagicArcEdge;

typedef struct {
    SVECTOR angles;
    SVECTOR segmentAngles;
    MATRIX view;
    MATRIX segment;
    MagicArcEdge middle;
    MagicArcEdge top;
    MagicArcEdge bottom;
    CVECTOR colors[4]; // of the outer edges and of the middle, with their far colors
    CVECTOR outer;
    CVECTOR inner;
    s32 pad98[2];
    s32 otz;
    s32 padA4;
    VECTOR corner;
} MagicArcWork;

#define ARC_WORK ((MagicArcWork*)PSX_SCRATCHPAD(0x000))

extern MagicArcEffect g_BattleEffectSlots[];
SVECTOR g_MagicCenter;

#define CLAMP(value, low, high) ((value) < (low) ? (low) : (value) > (high) ? (high) : (value))
#define SET_CORNER(to, from)                                                                                           \
    (to).vx = (from).vx;                                                                                               \
    (to).vy = (from).vy;                                                                                               \
    (to).vz = (from).vz

static inline void MagicFadeArc(MagicArcWork* work, s32 level) {
    SetFarColor(0, 0, 0);
    DpqColor3(&work->colors[0], &work->colors[1], &work->colors[2], level, &work->colors[0], &work->colors[1],
              &work->colors[2]);
    DpqColor(&work->colors[3], level, &work->colors[3]);
}

// Part of a ring of light around the middle of the targets. It grows, then turns, and is darker towards its ends.
// Original bug: `level` passes 0x1000 in the middle while the number of segments is odd, and the last corner is one
// step short of the color of the first.
void MagicDrawArc(void) {
    MagicArcWork* work = ARC_WORK;
    POLY_G4* prim = g_MagicPrimBuffer;
    MagicArcEffect* effect = CURRENT_EFFECT;
    s32 level;
    s32 segments;
    s32 half;
    s32 i;
    POLY_G4* lower;

    work->angles.vx = 0;
    work->angles.vy = effect->angle;
    work->angles.vz = 0;
    RotMatrix(&work->angles, &work->view);
    work->view.t[0] = g_MagicCenter.vx;
    work->view.t[1] = effect->height;
    work->view.t[2] = g_MagicCenter.vz;
    CompMatrix(&g_BattleWorldView.m, &work->view, &work->view);
    work->segmentAngles.vx = 0;
    work->segmentAngles.vy = effect->segmentAngle;
    work->segmentAngles.vz = 0;
    RotMatrix(&work->segmentAngles, &work->segment);
    work->middle.to.vx = effect->radius;
    work->middle.to.vy = 0;
    work->middle.to.vz = 0;
    work->top.to.vx = effect->radius - effect->taper - effect->taper;
    work->top.to.vy = -effect->halfHeight;
    work->top.to.vz = 0;
    work->bottom.to.vx = effect->radius - effect->taper;
    work->bottom.to.vy = effect->halfHeight;
    work->bottom.to.vz = 0;
    PRIM_WORD(work->colors[0]) = g_MagicArcColors[effect->palette];
    PRIM_WORD(work->colors[1]) = g_MagicArcColors[effect->palette + 1];
    PRIM_WORD(work->colors[2]) = g_MagicArcColors[effect->palette + 2];
    PRIM_WORD(work->colors[3]) = g_MagicArcColors[effect->palette + 3];
    if (effect->frame >= effect->fadeStart) {
        level = 0x1000 / effect->fadeFrames * (effect->frame - effect->fadeStart);
        MagicFadeArc(work, level);
    } else if (effect->frame < 6) {
        level = 0x1000 - effect->frame * 682;
        MagicFadeArc(work, level);
    }
    work->outer = work->colors[0];
    work->inner = work->colors[2];
    segments = effect->segments;
    half = segments / 2;
    gte_SetTransMatrix(&work->view);
    for (i = 0; i < segments; i++) {
        lower = prim + 1;
        work->middle.from = work->middle.to;
        gte_SetRotMatrix(&work->segment);
        gte_ldv0(&work->middle.from);
        gte_rtv0();
        work->top.from = work->top.to;
        gte_stlvnl(&work->corner);
        gte_ldv0(&work->top.from);
        gte_rtv0();
        SET_CORNER(work->middle.to, work->corner);
        work->bottom.from = work->bottom.to;
        gte_stlvnl(&work->corner);
        gte_ldv0(&work->bottom.from);
        gte_rtv0();
        SET_CORNER(work->top.to, work->corner);
        gte_stlvnl(&work->corner);
        SET_CORNER(work->bottom.to, work->corner);
        gte_SetRotMatrix(&work->view);
        gte_ldv3(&work->middle.from, &work->middle.to, &work->bottom.to);
        gte_rtpt();
        level = ((i < half ? i + 1 : segments - i) << 12) / half;
        gte_stsxy3(&lower->x0, &lower->x1, &lower->x3);
        gte_ldv3(&work->top.from, &work->top.to, &work->bottom.from);
        gte_rtpt();
        setPolyG4(prim);
        setPolyG4(lower);
        PRIM_WORD(prim->x2) = PRIM_WORD(lower->x0);
        PRIM_WORD(prim->x3) = PRIM_WORD(lower->x1);
        gte_stsxy3(&prim->x0, &prim->x1, &lower->x2);
        gte_avsz3();
        gte_stotz(&work->otz);
        gte_SetFarColor(work->colors[1].r, work->colors[1].g, work->colors[1].b);
        gte_ldrgb(&work->colors[0]);
        gte_lddp(level);
        gte_dpcs();
        PRIM_WORD(prim->r0) = PRIM_WORD(work->outer) | G4_CODE_TRANS;
        PRIM_WORD(prim->r2) = PRIM_WORD(work->inner);
        PRIM_WORD(lower->r0) = PRIM_WORD(work->inner) | G4_CODE_TRANS;
        PRIM_WORD(lower->r2) = PRIM_WORD(work->outer);
        gte_strgb(&work->outer);
        gte_SetFarColor(work->colors[3].r, work->colors[3].g, work->colors[3].b);
        gte_ldrgb(&work->colors[2]);
        gte_dpcs();
        PRIM_WORD(prim->r1) = PRIM_WORD(work->outer);
        PRIM_WORD(lower->r3) = PRIM_WORD(work->outer);
        gte_strgb(&work->inner);
        PRIM_WORD(prim->r3) = PRIM_WORD(work->inner);
        PRIM_WORD(lower->r1) = PRIM_WORD(work->inner);
        addPrim(&g_CurrentDb->ot[work->otz >> 2], prim);
        addPrim(&g_CurrentDb->ot[work->otz >> 2], lower);
#ifdef ARC_COUNTS_TRIANGLES
        g_BattleTrianglesTested += 2;
        g_BattleTrianglesDrawn += 2;
#endif
        prim += 2;
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->segments >= effect->maxSegments) {
            effect->angle += effect->turn;
        }
        effect->segments += effect->growth;
        effect->segments = CLAMP(effect->segments, 2, effect->maxSegments);
        effect->frame++;
    }
}

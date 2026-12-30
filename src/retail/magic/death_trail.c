//! PSYQ=3.3 CC1=2.6.3
#include "death.h"

// Draws the trail of death_swing.c.

SVECTOR g_MagicDeathPoints[DEATH_POINTS];

// Eight quads between the points of the last two calls of MagicProjectDeathPoints.
void MagicAddDeathRibbon(MagicDeathTrail* trail, s32 color, s32 lastColor) {
    POLY_G4* prim = g_MagicPrimBuffer;
    s32 depth;
    s32 next;
    s32 i;

    for (i = 0; i < DEATH_POINTS - 1; prim++) {
        next = i + 1;
        depth = trail->depths[i] + trail->depths[next] + trail->lastDepths[i] + trail->lastDepths[next];
        PRIM_WORD(prim->x0) = trail->points[next];
        PRIM_WORD(prim->x1) = trail->points[i];
        PRIM_WORD(prim->x2) = trail->lastPoints[next];
        PRIM_WORD(prim->x3) = trail->lastPoints[i];
        depth >>= 4;
        PRIM_WORD(prim->r0) = color;
        PRIM_WORD(prim->r1) = color;
        PRIM_WORD(prim->r2) = lastColor;
        PRIM_WORD(prim->r3) = lastColor;
        setPolyG4(prim);
        setSemiTrans(prim, 1);
        addPrim(&g_CurrentDb->ot[depth], prim);
        i = next;
    }
    g_MagicPrimBuffer = prim;
}

// Halves the way from the grip to the tip three times, all at the height of the grip.
void MagicProjectDeathPoints(MagicDeathTrail* trail, SVECTOR* grip, SVECTOR* tip) {
    s32 i;

    g_MagicDeathPoints[0] = *grip;
    g_MagicDeathPoints[8] = *tip;
    g_MagicDeathPoints[4].vx = (g_MagicDeathPoints[0].vx + g_MagicDeathPoints[8].vx) >> 1;
    g_MagicDeathPoints[4].vz = (g_MagicDeathPoints[0].vz + g_MagicDeathPoints[8].vz) >> 1;
    g_MagicDeathPoints[2].vx = (g_MagicDeathPoints[0].vx + g_MagicDeathPoints[4].vx) >> 1;
    g_MagicDeathPoints[2].vz = (g_MagicDeathPoints[0].vz + g_MagicDeathPoints[4].vz) >> 1;
    g_MagicDeathPoints[6].vx = (g_MagicDeathPoints[4].vx + g_MagicDeathPoints[8].vx) >> 1;
    g_MagicDeathPoints[6].vz = (g_MagicDeathPoints[4].vz + g_MagicDeathPoints[8].vz) >> 1;
    g_MagicDeathPoints[1].vx = (g_MagicDeathPoints[0].vx + g_MagicDeathPoints[2].vx) >> 1;
    g_MagicDeathPoints[1].vz = (g_MagicDeathPoints[0].vz + g_MagicDeathPoints[2].vz) >> 1;
    g_MagicDeathPoints[3].vx = (g_MagicDeathPoints[2].vx + g_MagicDeathPoints[4].vx) >> 1;
    g_MagicDeathPoints[3].vz = (g_MagicDeathPoints[2].vz + g_MagicDeathPoints[4].vz) >> 1;
    g_MagicDeathPoints[5].vx = (g_MagicDeathPoints[4].vx + g_MagicDeathPoints[6].vx) >> 1;
    g_MagicDeathPoints[5].vz = (g_MagicDeathPoints[4].vz + g_MagicDeathPoints[6].vz) >> 1;
    g_MagicDeathPoints[7].vx = (g_MagicDeathPoints[6].vx + g_MagicDeathPoints[8].vx) >> 1;
    g_MagicDeathPoints[7].vz = (g_MagicDeathPoints[6].vz + g_MagicDeathPoints[8].vz) >> 1;
    for (i = 0; i < DEATH_POINTS; i++) {
        g_MagicDeathPoints[i].vy = grip->vy;
        trail->depths[i] = RotTransPers(&g_MagicDeathPoints[i], &trail->points[i], &trail->depthCue, &trail->flag);
    }
}

// The quad between a blade and the one before it, in two given colors. Not used.
void MagicAddDeathQuad(MagicDeathTrail* trail, s32 color, s32 lastColor) {
    POLY_G4* prim = g_MagicPrimBuffer;
    s32 depth = (trail->lastDepth + trail->depth) >> 3;

    PRIM_WORD(prim->x0) = trail->points[1];
    PRIM_WORD(prim->x1) = trail->points[0];
    PRIM_WORD(prim->x2) = trail->lastPoints[1];
    PRIM_WORD(prim->x3) = trail->lastPoints[0];
    PRIM_WORD(prim->r0) = color;
    PRIM_WORD(prim->r1) = color;
    PRIM_WORD(prim->r2) = lastColor;
    PRIM_WORD(prim->r3) = lastColor;
    setPolyG4(prim);
    setSemiTrans(prim, 1);
    addPrim(&g_CurrentDb->ot[depth], prim);
    prim++;
    g_MagicPrimBuffer = prim;
}

// The same quad for a blade of the swing: the step sets how far its color is on the way from dark to red.
void MagicDrawDeathTrail(MagicDeathTrail* trail, s32 step, s32 count) {
    POLY_G4* prim;
    s32 depth;
    s32 color;
    s32 lastColor;

    DpqColor(&trail->colors[TRAIL_DARK].rgb, 0x1000 / count * step, &trail->colors[TRAIL_COLOR].rgb);
    prim = g_MagicPrimBuffer;
    color = trail->colors[TRAIL_COLOR].word;
    lastColor = trail->colors[TRAIL_LAST_COLOR].word;
    depth = (trail->lastDepth + trail->depth) >> 3;
    PRIM_WORD(prim->x0) = trail->points[0];
    PRIM_WORD(prim->x1) = trail->points[1];
    PRIM_WORD(prim->x2) = trail->lastPoints[0];
    PRIM_WORD(prim->x3) = trail->lastPoints[1];
    PRIM_WORD(prim->r0) = color;
    PRIM_WORD(prim->r1) = color;
    PRIM_WORD(prim->r2) = lastColor;
    PRIM_WORD(prim->r3) = lastColor;
    setPolyG4(prim);
    setSemiTrans(prim, 1);
    addPrim(&g_CurrentDb->ot[depth], prim);
    prim++;
    g_MagicPrimBuffer = prim;
}

void MagicProjectDeathBlade(MagicDeathTrail* trail, SVECTOR* grip, SVECTOR* tip) {
    trail->depth = RotTransPers(grip, &trail->points[0], &trail->depthCue, &trail->flag);
    RotTransPers(tip, &trail->points[1], &trail->depthCue, &trail->flag);
}

//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"
#include "effect_data.h"

#define TEXTURE_CENTER 0x60 // also the radius of the picture
#define TEXTURE_RING 6      // the width of a ring in the picture
#define RING_WIDTH 288
#define EDGE_COLOR (PRIM_POLY_GT4 << 24 | 0x202020) // never seen: MagicUpdatePortal sets all colours anew
#define SECTOR_ANGLE 0x80
#define PORTAL_EDGE 4560

typedef struct {
    SVECTOR center;
    SVECTOR edge[2];
    s32 otz;
    s32 depth;
    s32 flag;
} KnightPortalWork;

extern EffectSlot g_BattleEffectSlots[];
extern s32 g_MagicPortalPage;
extern KnightPortalWork* g_MagicPortalWork;

void MagicInitPortalMesh(void) {
    MagicTileGT4* quad;
    s32 i;
    s32 j;
    s32 k;
    s32 radius;
    s32 outer;
    s32 next;
    s32 angle;
    s32 nextAngle;

    for (i = 0; i < PORTAL_RINGS; i++) {
        radius = i * TEXTURE_RING;
        outer = radius + TEXTURE_RING;
        if (outer >= TEXTURE_CENTER) {
            outer = TEXTURE_CENTER - 1;
        }
        for (j = 0; j < PORTAL_SECTORS; j++) {
            next = j + 1;
            quad = &g_MagicPortalMesh->quads[i][j];
            quad->corners[0] = &g_MagicPortalMesh->verts[i][j];
            quad->corners[1] = &g_MagicPortalMesh->verts[i][next % PORTAL_SECTORS];
            quad->corners[2] = &g_MagicPortalMesh->verts[i + 1][j];
            quad->corners[3] = &g_MagicPortalMesh->verts[i + 1][next % PORTAL_SECTORS];
            angle = j * SECTOR_ANGLE;
            nextAngle = next * SECTOR_ANGLE;
            for (k = 0; k < 2; k++) {
                setlen(&quad->prims[k], 12);
                quad->prims[k].u0 = ((radius * rsin(angle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].v0 = ((radius * rcos(angle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].u1 = ((radius * rsin(nextAngle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].v1 = ((radius * rcos(nextAngle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].u2 = ((outer * rsin(angle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].v2 = ((outer * rcos(angle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].u3 = ((outer * rsin(nextAngle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].v3 = ((outer * rcos(nextAngle)) >> 12) + TEXTURE_CENTER;
                quad->prims[k].tpage = TPAGE(2, 2, 832, 0);
                if (i < PORTAL_RINGS - 1) {
                    PRIM_WORD(quad->prims[k].r0) = GT4_GREY;
                    PRIM_WORD(quad->prims[k].r1) = GT4_GREY;
                    PRIM_WORD(quad->prims[k].r2) = GT4_GREY;
                    PRIM_WORD(quad->prims[k].r3) = GT4_GREY;
                } else {
                    PRIM_WORD(quad->prims[k].r0) = EDGE_COLOR;
                    PRIM_WORD(quad->prims[k].r1) = EDGE_COLOR;
                    PRIM_WORD(quad->prims[k].r2) = EDGE_COLOR;
                    PRIM_WORD(quad->prims[k].r3) = EDGE_COLOR;
                }
            }
        }
    }

    for (i = 0; i < PORTAL_RINGS + 1; i++) {
        radius = i < PORTAL_RINGS ? i * RING_WIDTH : PORTAL_EDGE;
        for (j = 0; j < PORTAL_SECTORS; j++) {
            angle = j * SECTOR_ANGLE;
            g_MagicPortalMesh->verts[i][j].vx = (radius * rsin(angle)) >> 12;
            g_MagicPortalMesh->verts[i][j].vy = 0;
            g_MagicPortalMesh->verts[i][j].vz = (-radius * rcos(angle)) >> 12;
        }
        g_MagicPortalMesh->colors[i] = GT4_GREY;
    }
}

// The ground is deepest in the middle and gets darker outwards. Only the outer edge, the last entry of the colours,
// always keeps its full grey.
void MagicUpdatePortalHeight(s32 depth, s32 innerGrey, s32 outerGrey) {
    s32 ratio = (depth << 12) / 2500;
    s32 i;
    s32 j;
    s32 ease;
    s32 grey;

    for (i = 0; i < PORTAL_RINGS; i++) {
        ease = (i << 12) / (PORTAL_RINGS - 1);
        ease = MagicEaseCamera(ease, -0x3FF);
        for (j = 0; j < PORTAL_SECTORS; j++) {
            g_MagicPortalMesh->verts[i][j].vy = (depth * (FP12_ONE - ease)) >> 12;
        }
        grey = LERP(innerGrey, outerGrey, (ratio * ease) >> 12);
        // the grey for all three channels, with the code of the primitive on top
        g_MagicPortalMesh->colors[i] = PRIM_POLY_GT4 << 24 | grey | grey << 8 | grey << 16;
    }
}

// In the first 40 frames the ground sinks, then a black disc covers it for 30. In the last 40 nothing is drawn.
void MagicUpdatePortal(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 frame;
    s32 total;
    s32 i;
    s32 j;
    s32 ease;
    MagicTileGT4* quad;
    POLY_F3* fill;

    total = effect->frame;
    if (total == 0) {
        MagicCopyGround();
        MagicInitPortalMesh();
        effect->frame++;
        return;
    }
    frame = total;
    if (frame < 40) {
        if (frame < 10) {
            ease = (frame << 12) / 10;
            if (!g_BattlePaused) {
                ease = MagicEaseCamera(ease, 0x2FF);
                MagicUpdatePortalHeight((ease * 1000) >> 12, ((ease * -0x20) >> 12) + 0x80,
                                        ((ease * -0x60) >> 12) + 0x80);
            }
        } else {
            ease = ((frame - 10) << 12) / 30;
            if (!g_BattlePaused) {
                ease = MagicEaseCamera(ease, 0);
                MagicUpdatePortalHeight(((ease * 500) >> 12) + 1000, ((ease * -0x60) >> 12) + 0x60,
                                        ((ease * -0x20) >> 12) + 0x20);
            }
        }
        SetRotMatrix(&g_MagicView);
        SetTransMatrix(&g_MagicView);
        for (i = 0; i < PORTAL_RINGS; i++) {
            for (j = 0; j < PORTAL_SECTORS; j++) {
                quad = &g_MagicPortalMesh->quads[i][j];
                g_MagicPortalWork->otz =
                    RotAverage4(quad->corners[0], quad->corners[1], quad->corners[2], quad->corners[3],
                                (s32*)&quad->prims[g_MagicPortalPage].x0, (s32*)&quad->prims[g_MagicPortalPage].x1,
                                (s32*)&quad->prims[g_MagicPortalPage].x2, (s32*)&quad->prims[g_MagicPortalPage].x3,
                                &g_MagicPortalWork->depth, &g_MagicPortalWork->flag);
                if (!(g_MagicPortalWork->flag & GTE_CLIP_FLAGS)) {
                    PRIM_WORD(quad->prims[g_MagicPortalPage].r0) = PRIM_WORD(quad->prims[g_MagicPortalPage].r1) =
                        g_MagicPortalMesh->colors[i];
                    PRIM_WORD(quad->prims[g_MagicPortalPage].r2) = PRIM_WORD(quad->prims[g_MagicPortalPage].r3) =
                        g_MagicPortalMesh->colors[i + 1];
                    AddPrim(&g_CurrentDb->otShadow, &quad->prims[g_MagicPortalPage]);
                }
            }
        }
        g_MagicPortalPage ^= 1;
    } else if ((frame -= 40) < 30) {
        fill = g_BattlePrim;
        g_MagicPortalWork->center.vx = g_MagicPortalWork->center.vy = g_MagicPortalWork->center.vz =
            g_MagicPortalWork->edge[0].vy = g_MagicPortalWork->edge[1].vy = 0;
        SetRotMatrix(&g_MagicView);
        SetTransMatrix(&g_MagicView);
        for (i = 0; i < PORTAL_SECTORS; i++) {
            g_MagicPortalWork->edge[0].vx = (rsin(i * SECTOR_ANGLE) * PORTAL_EDGE) >> 12;
            g_MagicPortalWork->edge[0].vz = (rcos(i * SECTOR_ANGLE) * PORTAL_EDGE) >> 12;
            g_MagicPortalWork->edge[1].vx = (rsin((i + 1) * SECTOR_ANGLE) * PORTAL_EDGE) >> 12;
            g_MagicPortalWork->edge[1].vz = (rcos((i + 1) * SECTOR_ANGLE) * PORTAL_EDGE) >> 12;
            RotTransPers3(&g_MagicPortalWork->center, &g_MagicPortalWork->edge[0], &g_MagicPortalWork->edge[1],
                          (s32*)&fill->x0, (s32*)&fill->x1, (s32*)&fill->x2, &g_MagicPortalWork->depth,
                          &g_MagicPortalWork->flag);
            if (!(g_MagicPortalWork->flag & GTE_CLIP_FLAGS)) {
                setlen(fill, 4);
                PRIM_WORD(fill->r0) = PRIM_POLY_F3 << 24;
                AddPrim(&g_CurrentDb->otShadow, fill);
                fill++;
            }
        }
        g_BattlePrim = fill;
    } else if ((frame = total - 50) >= 30 && (frame = total - 80) >= 30) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

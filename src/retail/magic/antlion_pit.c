//! PSYQ=3.5
#include "antlion.h"
#include "effect_data.h"
#include "effect_prims.h"

extern AntlionEffect g_BattleEffectSlots[];

#define SEGMENT_ANGLE(segment) ((segment) * 256)

extern s32 g_MagicPitBuffer;
extern AntlionPitWork* g_MagicPitWork;

// Sixteen rings of sixteen faces. The picture of the whirling sand lies flat on them, with its middle in the pit's.
void MagicInitPitMesh(void) {
    AntlionPitQuad* quad;
    s32 ring;
    s32 segment;
    s32 inner;
    s32 outer;
    s32 radius;
    s32 i;
    s32 next;
    s32 angle;
    s32 nextAngle;

    for (ring = 0; ring < PIT_RINGS; ring++) {
        inner = ring * 4;
        outer = inner + 4;
        if (outer >= 64) {
            outer = 63;
        }
        for (segment = 0; segment < PIT_SEGMENTS; segment++) {
            next = segment + 1;
            quad = &g_MagicPitMesh->quads[ring][segment];
            quad->v[0] = &g_MagicPitMesh->verts[ring][segment];
            quad->v[1] = &g_MagicPitMesh->verts[ring][next % PIT_SEGMENTS];
            quad->v[2] = &g_MagicPitMesh->verts[ring + 1][segment];
            quad->v[3] = &g_MagicPitMesh->verts[ring + 1][next % PIT_SEGMENTS];
            angle = SEGMENT_ANGLE(segment);
            nextAngle = SEGMENT_ANGLE(next);
            for (i = 0; i < 2; i++) {
                setlen(&quad->groundPrims[i], 12);
                quad->groundPrims[i].tpage = TPAGE(2, 1, 896, 0);
            }
            for (i = 0; i < 4; i++) {
                setlen(&quad->sandPrims[i], 12);
                quad->sandPrims[i].u0 = ((inner * rsin(angle)) >> 11) + 128;
                quad->sandPrims[i].v0 = ((inner * rcos(angle)) >> 11) + 128;
                quad->sandPrims[i].u1 = ((inner * rsin(nextAngle)) >> 11) + 128;
                quad->sandPrims[i].v1 = ((inner * rcos(nextAngle)) >> 11) + 128;
                quad->sandPrims[i].u2 = ((outer * rsin(angle)) >> 11) + 128;
                quad->sandPrims[i].v2 = ((outer * rcos(angle)) >> 11) + 128;
                quad->sandPrims[i].u3 = ((outer * rsin(nextAngle)) >> 11) + 128;
                quad->sandPrims[i].v3 = ((outer * rcos(nextAngle)) >> 11) + 128;
                quad->sandPrims[i].tpage = PAGE_256(1, 768, 0);
                quad->sandPrims[i].clut = PALETTE_256(0);
            }
        }
    }
    for (ring = 0; ring < PIT_RINGS + 1; ring++) {
        radius = ring < PIT_RINGS ? ring * 256 : 0xFC0;
        for (segment = 0; segment < PIT_SEGMENTS; segment++) {
            angle = SEGMENT_ANGLE(segment);
            g_MagicPitMesh->verts[ring][segment].vx = (radius * rsin(angle)) >> 12;
            g_MagicPitMesh->verts[ring][segment].vy = 0;
            g_MagicPitMesh->verts[ring][segment].vz = (-radius * rcos(angle)) >> 12;
        }
        PRIM_WORD(g_MagicPitMesh->colors[ring]) = GT4_GREY;
    }
    g_MagicPitScale = 0;
}

// The pit is deepest in the middle and gets darker towards it.
void MagicDeformPitMesh(s32 depth, s32 innerGrey, s32 outerGrey) {
    s32 ring;
    s32 i;
    s32 ease;
    s32 ratio;
    s32 grey;

    ratio = (depth << 12) / PIT_DEPTH;
    for (ring = 0; ring < PIT_RINGS; ring++) {
        ease = (ring << 12) / (PIT_RINGS - 1);
        ease = MagicEaseCamera(ease, -1023);
        for (i = 0; i < PIT_SEGMENTS; i++) {
            g_MagicPitMesh->verts[ring][i].vy = (depth * (FP12_ONE - ease)) >> 12;
        }
        grey = innerGrey + (((outerGrey - innerGrey) * ((ratio * ease) >> 12)) >> 12);
        // the grey for all three channels, with the code of the primitive on top
        PRIM_WORD(g_MagicPitMesh->colors[ring]) = (PRIM_POLY_GT4 << 24) | grey | grey << 8 | grey << 16;
    }
}

// Draws the ground again, with the picture of the stage on the faces.
void MagicDrawPit(MATRIX* view) {
    AntlionPitQuad* quad;
    POLY_GT4* prim;
    s32 ring;
    s32 segment;
    s32 inner;
    s32 outer;

    g_MagicPitWork->scale.vx = g_MagicPitWork->scale.vy = g_MagicPitWork->scale.vz = g_MagicPitScale;
    g_MagicPitWork->mat = *view;
    ScaleMatrix(&g_MagicPitWork->mat, &g_MagicPitWork->scale);
    SetRotMatrix(&g_MagicPitWork->mat);
    SetTransMatrix(&g_MagicPitWork->mat);
    for (ring = 0; ring < PIT_RINGS; ring++) {
        inner = ring * 4;
        outer = inner + 4;
        if (outer >= 64) {
            outer = 63;
        }
        for (segment = 0; segment < PIT_SEGMENTS; segment++) {
            quad = &g_MagicPitMesh->quads[ring][segment];
            prim = &quad->groundPrims[g_MagicPitBuffer];
            g_MagicPitWork->otz =
                RotAverage4(quad->v[0], quad->v[1], quad->v[2], quad->v[3], (s32*)&prim->x0, (s32*)&prim->x1,
                            (s32*)&prim->x2, (s32*)&prim->x3, &g_MagicPitWork->p, &g_MagicPitWork->flag);
            if (g_MagicPitWork->flag & GTE_CLIP_FLAGS) {
                continue;
            }
#define PICTURE_U(radius, angle) ((((((radius) * rsin(angle)) >> 12) * g_MagicPitScale) >> 12) + 64)
#define PICTURE_V(radius, angle) ((((((radius) * rcos(angle)) >> 11) * g_MagicPitScale) >> 12) + 128)
            quad->groundPrims[g_MagicPitBuffer].u0 = PICTURE_U(inner, SEGMENT_ANGLE(segment));
            quad->groundPrims[g_MagicPitBuffer].v0 = PICTURE_V(inner, SEGMENT_ANGLE(segment));
            quad->groundPrims[g_MagicPitBuffer].u1 = PICTURE_U(inner, SEGMENT_ANGLE(segment + 1));
            quad->groundPrims[g_MagicPitBuffer].v1 = PICTURE_V(inner, SEGMENT_ANGLE(segment + 1));
            quad->groundPrims[g_MagicPitBuffer].u2 = PICTURE_U(outer, SEGMENT_ANGLE(segment));
            quad->groundPrims[g_MagicPitBuffer].v2 = PICTURE_V(outer, SEGMENT_ANGLE(segment));
            quad->groundPrims[g_MagicPitBuffer].u3 = PICTURE_U(outer, SEGMENT_ANGLE(segment + 1));
            quad->groundPrims[g_MagicPitBuffer].v3 = PICTURE_V(outer, SEGMENT_ANGLE(segment + 1));
            PRIM_WORD(quad->groundPrims[g_MagicPitBuffer].r0) = PRIM_WORD(quad->groundPrims[g_MagicPitBuffer].r1) =
                PRIM_WORD(g_MagicPitMesh->colors[ring]);
            PRIM_WORD(quad->groundPrims[g_MagicPitBuffer].r2) = PRIM_WORD(quad->groundPrims[g_MagicPitBuffer].r3) =
                PRIM_WORD(g_MagicPitMesh->colors[ring + 1]);
            AddPrim(&g_CurrentDb->otShadow, &quad->groundPrims[g_MagicPitBuffer]);
        }
    }
    g_MagicPitBuffer ^= 1;
}

// Opens the pit, keeps it open and closes it.
void MagicUpdatePit(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 time;
    s32 scale;

    if (frame == 0) {
        MagicCopyGround();
        MagicInitPitMesh();
        effect->frame++;
    } else {
        time = frame;
        if (time < PIT_OPEN_FRAMES) {
            scale = (time << 12) / PIT_OPEN_FRAMES;
            g_MagicPitScale = scale;
            scale = MagicEaseCamera(scale, 0x3FF);
            MagicDeformPitMesh((scale * PIT_DEPTH) >> 12, (-(scale * 80) >> 12) + 128, 128);
        } else {
            time -= PIT_OPEN_FRAMES;
            if (time < PIT_STAY_FRAMES) {
                g_MagicPitScale = 0x1000;
            } else {
                time -= PIT_STAY_FRAMES;
                if (time < PIT_CLOSE_FRAMES) {
                    scale = ((PIT_CLOSE_FRAMES - time) << 12) / PIT_CLOSE_FRAMES;
                    g_MagicPitScale = scale;
                    scale = MagicEaseCamera(scale, 0);
                    MagicDeformPitMesh((scale * PIT_DEPTH) >> 12, (-(scale * 80) >> 12) + 128, 128);
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
        if (!g_BattlePaused) {
            effect->frame++;
        }
    }
}

// Draws the ground until the pit is closed. MagicUpdatePit only moves it.
void MagicDrawPitEffect(void) {
    AntlionEffect* effect = CURRENT_EFFECT;

    if (effect->frame < PIT_FRAMES) {
        MagicDrawPit(&g_MagicView);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

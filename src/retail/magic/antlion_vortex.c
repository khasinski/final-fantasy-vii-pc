//! PSYQ=3.5
#include "antlion.h"
#include "effect_prims.h"

extern AntlionEffect g_BattleEffectSlots[];
extern s32 g_MagicVortexBuffer;
extern AntlionPitWork* g_MagicVortexWork;

// One layer of whirling sand over the pit. The four sets of polygons serve two layers of two frames.
void MagicDrawVortexLayer(MATRIX* view, s32 fade) {
    AntlionPitQuad* quad;
    POLY_GT4* prim;
    s32 ring;
    s32 segment;

    g_MagicVortexWork->scale.vx = g_MagicVortexWork->scale.vy = g_MagicVortexWork->scale.vz = g_MagicPitScale;
    g_MagicVortexWork->mat = *view;
    ScaleMatrix(&g_MagicVortexWork->mat, &g_MagicVortexWork->scale);
    SetRotMatrix(&g_MagicVortexWork->mat);
    SetTransMatrix(&g_MagicVortexWork->mat);
    BattleAddDrawModePrim(g_CurrentDb->otShadow, BLEND_SUBTRACT);
    for (ring = 0; ring < PIT_RINGS; ring++) {
        for (segment = 0; segment < PIT_SEGMENTS; segment++) {
            quad = &g_MagicPitMesh->quads[ring][segment];
            prim = &quad->sandPrims[g_MagicVortexBuffer];
            g_MagicVortexWork->otz =
                RotAverage4(quad->v[0], quad->v[1], quad->v[2], quad->v[3], (s32*)&prim->x0, (s32*)&prim->x1,
                            (s32*)&prim->x2, (s32*)&prim->x3, &g_MagicVortexWork->p, &g_MagicVortexWork->flag);
            if (g_MagicVortexWork->flag & GTE_CLIP_FLAGS) {
                continue;
            }
            SetFarColor(0, 0, 0);
            DpqColor(&g_MagicPitMesh->colors[ring], fade, &g_MagicVortexWork->color);
            g_MagicVortexWork->color.cd = PRIM_POLY_GT4 | PRIM_TRANS;
            PRIM_WORD(quad->sandPrims[g_MagicVortexBuffer].r0) = PRIM_WORD(quad->sandPrims[g_MagicVortexBuffer].r1) =
                PRIM_WORD(g_MagicVortexWork->color);
            DpqColor(&g_MagicPitMesh->colors[ring + 1], fade, &g_MagicVortexWork->color);
            PRIM_WORD(quad->sandPrims[g_MagicVortexBuffer].r2) = PRIM_WORD(quad->sandPrims[g_MagicVortexBuffer].r3) =
                PRIM_WORD(g_MagicVortexWork->color);
            AddPrim(&g_CurrentDb->otShadow, &quad->sandPrims[g_MagicVortexBuffer]);
        }
    }
    g_MagicVortexBuffer = (g_MagicVortexBuffer + 1) & 3;
}

// Two layers turn at different speeds, also in a pause. They are at most half as bright as the ground.
void MagicUpdateVortex(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    SVECTOR unused; // the original reserves this space
    MATRIX mat;
    s32 frame = effect->frame;
    s32 fade;
    s32 level;

    if (frame < PIT_OPEN_FRAMES) {
        fade = 0x1000 - (frame << 12) / PIT_OPEN_FRAMES;
    } else {
        frame -= PIT_OPEN_FRAMES;
        if (frame < PIT_STAY_FRAMES) {
            fade = 0;
        } else {
            frame -= PIT_STAY_FRAMES;
            if (frame < PIT_CLOSE_FRAMES) {
                fade = (frame << 12) / PIT_CLOSE_FRAMES;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    RotMatrix(&g_MagicVortexRot0, &mat);
    mat.t[0] = mat.t[1] = mat.t[2] = 0;
    CompMatrix(&g_MagicView, &mat, &mat);
    level = (((fade - 0x1000) * 0x800) >> 12) + 0x1000;
    MagicDrawVortexLayer(&mat, level);
    g_MagicVortexRot0.vy += 256;
    RotMatrix(&g_MagicVortexRot1, &mat);
    mat.t[0] = mat.t[1] = mat.t[2] = 0;
    CompMatrix(&g_MagicView, &mat, &mat);
    MagicDrawVortexLayer(&mat, level);
    g_MagicVortexRot1.vy += 128;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

static inline s32 Lerp(s32 from, s32 to, s32 part) { return from + (((to - from) * part) >> 12); }

// How deep the ground is at a place on the battlefield. The drawn mesh is scaled in its depth too, which is left out
// here: things are deeper than the ground while the pit opens or closes.
s32 MagicGetPitHeight(SVECTOR* pos) {
    s32 z;
    s32 radius;
    s32 ring;

    if (g_MagicPitScale != 0) {
        z = pos->vz - g_MagicPlace.t[2];
        radius = SquareRoot0(pos->vx * pos->vx + z * z) / 64;
        radius = (radius << 12) / g_MagicPitScale;
        ring = radius / 4;
        if (ring < PIT_RINGS) {
            return Lerp(g_MagicPitMesh->verts[ring][0].vy, g_MagicPitMesh->verts[ring + 1][0].vy,
                        ((radius - ring * 4) << 12) / 4);
        }
    }
    return 0;
}

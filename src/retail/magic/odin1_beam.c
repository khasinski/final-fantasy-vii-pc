//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"
#include "effect_prims.h"

extern SVECTOR g_MagicBeamCorners[4];
extern ScaledProjectWork* g_MagicBeamWork; // in the scratchpad
extern SVECTOR g_MagicRayCorners[3];
extern ScaledProjectWork* g_MagicRayWork; // in the scratchpad

// A beam of light that shines down from the hole in the clouds, brightest at its lower end. The start frame is the
// frame of the act in which the beam starts: none outlives the act.
void MagicDrawBeam(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    POLY_G4* poly = g_BattlePrim;
    s32 ratio;
    u8 level;

    if (frame < 5) {
        ratio = (frame << 12) / 5;
        level = (ratio * 0xFF) >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            ratio = (frame << 12) / 5;
            level = ((ratio * -0xFF) >> 12) - 1;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    poly->r2 = poly->r3 = level;
    poly->g2 = poly->g3 = level;
    poly->b2 = poly->b3 = level;
    effect->rotation.vz = g_MagicBeamTilt;
    RotMatrixYXZ(&effect->rotation, &g_MagicBeamWork->matrix);
    g_MagicBeamWork->matrix.t[0] = effect->pos.vx;
    g_MagicBeamWork->matrix.t[1] = effect->pos.vy;
    g_MagicBeamWork->matrix.t[2] = effect->pos.vz;
    g_MagicBeamWork->scale.vx = g_MagicBeamWork->scale.vy = g_MagicBeamWork->scale.vz = effect->scale;
    ScaleMatrix(&g_MagicBeamWork->matrix, &g_MagicBeamWork->scale);
    CompMatrix(&g_MagicView, &g_MagicBeamWork->matrix, &g_MagicBeamWork->matrix);
    SetRotMatrix(&g_MagicBeamWork->matrix);
    SetTransMatrix(&g_MagicBeamWork->matrix);
    g_MagicBeamWork->otz = RotAverage4(&g_MagicBeamCorners[0], &g_MagicBeamCorners[1], &g_MagicBeamCorners[2],
                                       &g_MagicBeamCorners[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                                       (s32*)&poly->x3, &g_MagicBeamWork->p, &g_MagicBeamWork->flag);
    if (!(g_MagicBeamWork->flag & GTE_CLIP_FLAGS)) {
        setlen(poly, 8);
        PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) = G4_CODE_TRANS;
        AddPrim(&g_CurrentDb->otFront[1], poly);
        g_BattlePrim = poly + 1;
    }
    if (!g_BattlePaused) {
        if (++effect->frame + effect->startFrame >= 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ray that comes down from a point high above the target, before the spear falls there. The start frame is that of
// the act, too.
void MagicDrawRay(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    POLY_G3* poly = g_BattlePrim;
    s32 ratio;
    s32 level;

    if (frame < 5) {
        ratio = (frame << 12) / 5;
        level = (ratio * 0xFF) >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            ratio = (frame << 12) / 5;
            level = ((ratio * -0xFF) >> 12) - 1;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    poly->r0 = level;
    poly->g0 = level;
    poly->b0 = level;
    RotMatrixYXZ(&effect->rotation, &g_MagicRayWork->matrix);
    g_MagicRayWork->matrix.t[0] = effect->pos.vx;
    g_MagicRayWork->matrix.t[1] = effect->pos.vy;
    g_MagicRayWork->matrix.t[2] = effect->pos.vz;
    g_MagicRayWork->scale.vx = g_MagicRayWork->scale.vy = g_MagicRayWork->scale.vz = effect->scale;
    ScaleMatrix(&g_MagicRayWork->matrix, &g_MagicRayWork->scale);
    CompMatrix(&g_MagicView, &g_MagicRayWork->matrix, &g_MagicRayWork->matrix);
    SetRotMatrix(&g_MagicRayWork->matrix);
    SetTransMatrix(&g_MagicRayWork->matrix);
    g_MagicRayCorners[1].vz = -effect->width;
    g_MagicRayCorners[2].vz = effect->width;
    g_MagicRayWork->otz =
        RotTransPers3(&g_MagicRayCorners[0], &g_MagicRayCorners[1], &g_MagicRayCorners[2], (s32*)&poly->x0,
                      (s32*)&poly->x1, (s32*)&poly->x2, &g_MagicRayWork->p, &g_MagicRayWork->flag);
    if (!(g_MagicRayWork->flag & GTE_CLIP_FLAGS)) {
        setlen(poly, 6);
        poly->code = PRIM_POLY_G3 | PRIM_TRANS;
        PRIM_WORD(poly->r2) = PRIM_WORD(poly->r1) = G3_CODE_TRANS;
        AddPrim(&g_CurrentDb->otFront[1], poly);
        g_BattlePrim = poly + 1;
    }
    if (!g_BattlePaused) {
        if (++effect->frame + effect->startFrame >= 25) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

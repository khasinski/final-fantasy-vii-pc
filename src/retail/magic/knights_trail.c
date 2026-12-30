//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

#define TRAIL_STEPS 8

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR ends[2];
    KnightTrailDesc* desc;
    KnightModel* knight;
    s16 duration;
    s16 pad1E;
} HOST_SLOT KnightTrailEffect;

typedef struct {
    s32 otz;
    s32 depth;
    s32 flag;
    SVECTOR ends[2];
    SVECTOR edge[2];
    SVECTOR pivot;
    SVECTOR lastEdge[2];
    VECTOR dir;
    VECTOR pad54;
    MATRIX m;
    CVECTOR color;
} KnightTrailWork;

extern KnightTrailEffect g_BattleEffectSlots[];
extern KnightTrailWork* g_MagicTrailWork;
extern MATRIX g_MagicIdentity;

// The band that a sword leaves behind since the last frame, in steps on an arc around the hand.
void MagicDrawSwordTrail(void) {
    KnightTrailEffect* effect = CURRENT_EFFECT;
    KnightTrailDesc* desc = effect->desc;
    KnightModel* knight = effect->knight;
    POLY_G4* poly;
    s32 length0; // from the hand to each end
    s32 length1;
    s32 part0;
    s32 part1;
    s32 lastT;
    s32 t;
    s32 i;

    if (knight->flags & KNIGHT_IN_VIEW) {
        SetRotMatrix(&knight->bones[knight->swordBone].m);
        SetTransMatrix(&knight->bones[knight->swordBone].m);
    } else {
        BattleComputeRelativeMatrix(&g_MagicView, &knight->bones[knight->swordBone].m, &g_MagicTrailWork->m);
        SetRotMatrix(&g_MagicTrailWork->m);
        SetTransMatrix(&g_MagicTrailWork->m);
    }
    RotTrans(&desc->ends[0], &g_MagicTrailWork->dir, &g_MagicTrailWork->flag);
    g_MagicTrailWork->ends[0].vx = g_MagicTrailWork->dir.vx;
    g_MagicTrailWork->ends[0].vy = g_MagicTrailWork->dir.vy;
    g_MagicTrailWork->ends[0].vz = g_MagicTrailWork->dir.vz;
    RotTrans(&desc->ends[1], &g_MagicTrailWork->dir, &g_MagicTrailWork->flag);
    g_MagicTrailWork->ends[1].vx = g_MagicTrailWork->dir.vx;
    g_MagicTrailWork->ends[1].vy = g_MagicTrailWork->dir.vy;
    g_MagicTrailWork->ends[1].vz = g_MagicTrailWork->dir.vz;

    length0 = (abs(desc->ends[0].vz) * knight->scale) >> 12;
    length1 = (abs(desc->ends[1].vz) * knight->scale) >> 12;
    if (length0 + length1 != 0) {
        part0 = abs((length0 << 12) / (length0 + length1));
        part1 = abs((length1 << 12) / (length0 + length1));
    } else {
        part0 = part1 = 0;
    }

    g_MagicTrailWork->lastEdge[0] = effect->ends[0];
    g_MagicTrailWork->lastEdge[1] = effect->ends[1];
    SetFarColor(0, 0, 0);
    lastT = 0;
    if (effect->frame >= 2) {
        if (knight->flags & KNIGHT_IN_VIEW) {
            SetRotMatrix(&g_MagicIdentity);
            SetTransMatrix(&g_MagicIdentity);
        } else {
            SetRotMatrix(&g_MagicView);
            SetTransMatrix(&g_MagicView);
        }
        poly = g_BattlePrim;
        for (i = 1; i <= TRAIL_STEPS; i++) {
            t = (i << 12) / TRAIL_STEPS;
            g_MagicTrailWork->edge[0].vx = LERP(effect->ends[0].vx, g_MagicTrailWork->ends[0].vx, t);
            g_MagicTrailWork->edge[0].vy = LERP(effect->ends[0].vy, g_MagicTrailWork->ends[0].vy, t);
            g_MagicTrailWork->edge[0].vz = LERP(effect->ends[0].vz, g_MagicTrailWork->ends[0].vz, t);
            g_MagicTrailWork->edge[1].vx = LERP(effect->ends[1].vx, g_MagicTrailWork->ends[1].vx, t);
            g_MagicTrailWork->edge[1].vy = LERP(effect->ends[1].vy, g_MagicTrailWork->ends[1].vy, t);
            g_MagicTrailWork->edge[1].vz = LERP(effect->ends[1].vz, g_MagicTrailWork->ends[1].vz, t);
            g_MagicTrailWork->pivot.vx =
                (g_MagicTrailWork->edge[0].vx * part1 + g_MagicTrailWork->edge[1].vx * part0) >> 12;
            g_MagicTrailWork->pivot.vy =
                (g_MagicTrailWork->edge[0].vy * part1 + g_MagicTrailWork->edge[1].vy * part0) >> 12;
            g_MagicTrailWork->pivot.vz =
                (g_MagicTrailWork->edge[0].vz * part1 + g_MagicTrailWork->edge[1].vz * part0) >> 12;

            g_MagicTrailWork->dir.vx = g_MagicTrailWork->edge[0].vx - g_MagicTrailWork->pivot.vx;
            g_MagicTrailWork->dir.vy = g_MagicTrailWork->edge[0].vy - g_MagicTrailWork->pivot.vy;
            g_MagicTrailWork->dir.vz = g_MagicTrailWork->edge[0].vz - g_MagicTrailWork->pivot.vz;
            VectorNormal(&g_MagicTrailWork->dir, &g_MagicTrailWork->dir);
            g_MagicTrailWork->edge[0].vx = g_MagicTrailWork->pivot.vx + ((length0 * g_MagicTrailWork->dir.vx) >> 12);
            g_MagicTrailWork->edge[0].vy = g_MagicTrailWork->pivot.vy + ((length0 * g_MagicTrailWork->dir.vy) >> 12);
            g_MagicTrailWork->edge[0].vz = g_MagicTrailWork->pivot.vz + ((length0 * g_MagicTrailWork->dir.vz) >> 12);

            g_MagicTrailWork->dir.vx = g_MagicTrailWork->edge[1].vx - g_MagicTrailWork->pivot.vx;
            g_MagicTrailWork->dir.vy = g_MagicTrailWork->edge[1].vy - g_MagicTrailWork->pivot.vy;
            g_MagicTrailWork->dir.vz = g_MagicTrailWork->edge[1].vz - g_MagicTrailWork->pivot.vz;
            VectorNormal(&g_MagicTrailWork->dir, &g_MagicTrailWork->dir);
            g_MagicTrailWork->edge[1].vx = g_MagicTrailWork->pivot.vx + ((length1 * g_MagicTrailWork->dir.vx) >> 12);
            g_MagicTrailWork->edge[1].vy = g_MagicTrailWork->pivot.vy + ((length1 * g_MagicTrailWork->dir.vy) >> 12);
            g_MagicTrailWork->edge[1].vz = g_MagicTrailWork->pivot.vz + ((length1 * g_MagicTrailWork->dir.vz) >> 12);

            g_MagicTrailWork->otz =
                RotAverage4(&g_MagicTrailWork->lastEdge[0], &g_MagicTrailWork->lastEdge[1], &g_MagicTrailWork->edge[0],
                            &g_MagicTrailWork->edge[1], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                            (s32*)&poly->x3, &g_MagicTrailWork->depth, &g_MagicTrailWork->flag);
            if (!(g_MagicTrailWork->flag & GTE_CLIP_FLAGS)) {
                setlen(poly, 8);
                DpqColor(&desc->color, 0x1000 - lastT, &g_MagicTrailWork->color);
                PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) =
                    (PRIM_WORD(g_MagicTrailWork->color) & 0xFFFFFF) | G4_CODE_TRANS;
                DpqColor(&desc->color, 0x1000 - t, &g_MagicTrailWork->color);
                PRIM_WORD(poly->r2) = PRIM_WORD(poly->r3) = PRIM_WORD(g_MagicTrailWork->color);
                AddPrim(&g_CurrentDb->ot[g_MagicTrailWork->otz >> 2], poly);
                poly++;
            }
            lastT = t;
            g_MagicTrailWork->lastEdge[0] = g_MagicTrailWork->edge[0];
            g_MagicTrailWork->lastEdge[1] = g_MagicTrailWork->edge[1];
        }
        g_BattlePrim = poly;
    }

    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= effect->duration - 1) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->ends[0] = g_MagicTrailWork->ends[0];
        effect->ends[1] = g_MagicTrailWork->ends[1];
    }
}

void MagicSpawnSwordTrail(KnightModel* knight, s32 duration, KnightTrailDesc* desc) {
    KnightTrailEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSwordTrail)];

    effect->knight = knight;
    effect->duration = duration;
    effect->desc = desc;
}

//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"
#include "effect_prims.h"
#include "summon_camera.h"

typedef struct {
    SVECTOR rotation;
    VECTOR scale; // or an end of the spear, for the trail
    MATRIX matrix;
    s32 depth;
    s32 p;
    s32 flag;
} MagicSpearWork;

#define ODIN_SPEAR_BONE 8
#define SPEAR_TIP 2681 // the y of g_MagicSpearEnds[1]

// The parts of its way, in frames
#define HOLD_FRAMES 162
#define THROW_FRAMES 18
#define FLIGHT_FRAMES 35
#define AWAY_FRAMES 45
#define HIT_FRAMES 35

// Its slope in them
#define THROW_ANGLE 1995
#define FLIGHT_ANGLE 0x540

extern ModelRenderDesc g_MagicSpear;
extern ModelRenderDesc g_MagicSpearShine;
extern MATRIX g_MagicSpearMatrix;
extern MATRIX g_MagicSpearOffset;
extern SVECTOR g_MagicSpearEnds[2];
SVECTOR g_MagicSpearTrail[2][2]; // where the ends were, by frame
extern s32 g_MagicSpearTrailStep;
extern s32 g_MagicSpearHasTrail;
extern MagicSpearWork* g_MagicSpearWork; // in the scratchpad

// In the hand, thrown up out of sight, flying up through the clouds from large to small, and down into the target.
void MagicDrawSpear(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    MATRIX* hand = &g_BattleModels[EFFECT_MODEL_SLOT].bones[ODIN_SPEAR_BONE].m;
    MATRIX* matrix;
    POLY_G4* poly;
    s32 progress;

    if (frame < HOLD_FRAMES) {
        matrix = hand;
    } else if ((frame -= HOLD_FRAMES) < THROW_FRAMES) {
        if (frame == 0) {
            BattleComputeRelativeMatrix(&g_MagicView, hand, &g_MagicSpearMatrix);
            effect->pos.vx = g_MagicSpearMatrix.t[0];
            effect->pos.vy = g_MagicSpearMatrix.t[1];
            effect->pos.vz = g_MagicSpearMatrix.t[2];
            g_MagicSpearWork->rotation.vx = THROW_ANGLE;
            g_MagicSpearWork->rotation.vy = 0;
            g_MagicSpearWork->rotation.vz = 0;
            RotMatrixYXZ(&g_MagicSpearWork->rotation, &g_MagicSpearMatrix);
            effect->rotation.vx = 0;
            effect->rotation.vy = (rcos(THROW_ANGLE) * 30000) >> 12;
            effect->rotation.vz = (rsin(THROW_ANGLE) * 30000) >> 12;
        }
        if (!g_BattlePaused) {
            progress = MagicEaseCamera((frame << 12) / THROW_FRAMES, -0x380);
            g_MagicSpearMatrix.t[0] = effect->pos.vx + ((effect->rotation.vx * progress) >> 12);
            g_MagicSpearMatrix.t[1] = effect->pos.vy + ((effect->rotation.vy * progress) >> 12);
            g_MagicSpearMatrix.t[2] = effect->pos.vz + ((effect->rotation.vz * progress) >> 12);
        }
        CompMatrix(&g_MagicView, &g_MagicSpearMatrix, &g_MagicSpearWork->matrix);
        g_MagicSpearWork->scale.vx = g_MagicSpearWork->scale.vy = g_MagicSpearWork->scale.vz =
            ((MagicEaseCamera((frame << 12) / THROW_FRAMES, -0x280) * 0x2000) >> 12) + 0x1000;
        ScaleMatrix(&g_MagicSpearWork->matrix, &g_MagicSpearWork->scale);
        g_MagicSpearHasTrail = 0;
        matrix = &g_MagicSpearWork->matrix;
    } else if ((frame -= THROW_FRAMES) < FLIGHT_FRAMES) {
        if (frame == 0) {
            g_MagicSpearWork->rotation.vx = FLIGHT_ANGLE;
            g_MagicSpearWork->rotation.vy = 0;
            g_MagicSpearWork->rotation.vz = 0;
            RotMatrixYXZ(&g_MagicSpearWork->rotation, &g_MagicSpearMatrix);
            effect->rotation.vx = 0;
            effect->rotation.vy = (rcos(FLIGHT_ANGLE) * 7000) >> 12;
            effect->rotation.vz = (rsin(FLIGHT_ANGLE) * 7000) >> 12;
            effect->pos.vx = 0;
            effect->pos.vy = -20000 - effect->rotation.vy;
            effect->pos.vz = -effect->rotation.vz;
            // The clouds, at (0, -20000, 0), are at 20/35 of the way.
            effect->rotation.vx = 0;
            effect->rotation.vy = effect->rotation.vy * FLIGHT_FRAMES / 20;
            effect->rotation.vz = effect->rotation.vz * FLIGHT_FRAMES / 20;
            g_MagicSpearHasTrail = 0;
        }
        if (!g_BattlePaused) {
            progress = MagicEaseCamera((frame << 12) / FLIGHT_FRAMES, 0x1FF);
            g_MagicSpearMatrix.t[0] = effect->pos.vx + ((effect->rotation.vx * progress) >> 12);
            g_MagicSpearMatrix.t[1] = effect->pos.vy + ((effect->rotation.vy * progress) >> 12);
            g_MagicSpearMatrix.t[2] = effect->pos.vz + ((effect->rotation.vz * progress) >> 12);
        }
        CompMatrix(&g_MagicView, &g_MagicSpearMatrix, &g_MagicSpearWork->matrix);
        progress = MagicEaseCamera((frame << 12) / FLIGHT_FRAMES, 0x4FF);
        g_MagicSpearWork->scale.vx = g_MagicSpearWork->scale.vy = g_MagicSpearWork->scale.vz =
            ((progress * -0xEE00) >> 12) + 0xF000;
        ScaleMatrix(&g_MagicSpearWork->matrix, &g_MagicSpearWork->scale);
        g_MagicSpearOffset.t[1] = SPEAR_TIP - ((g_MagicSpearWork->scale.vy * SPEAR_TIP) >> 12);
        CompMatrix(&g_MagicSpearWork->matrix, &g_MagicSpearOffset, &g_MagicSpearWork->matrix);
        matrix = &g_MagicSpearWork->matrix;
    } else if ((frame -= FLIGHT_FRAMES) < AWAY_FRAMES) {
        if (!g_BattlePaused) {
            effect->frame++;
        }
        return;
    } else if ((frame -= AWAY_FRAMES) < HIT_FRAMES) {
        if (frame == 0) {
            g_MagicSpearMatrix.t[0] = 0;
            g_MagicSpearMatrix.t[1] = -17700;
            g_MagicSpearMatrix.t[2] = ODIN_DISTANCE;
            g_MagicSpearWork->rotation.vx = 0;
            g_MagicSpearWork->rotation.vy = 0;
            g_MagicSpearWork->rotation.vz = 0;
            RotMatrixYXZ(&g_MagicSpearWork->rotation, &g_MagicSpearMatrix);
            g_MagicSpearHasTrail = 0;
        }
        if (frame < 5 && !g_BattlePaused) {
            g_MagicSpearMatrix.t[1] += 3000;
        }
        CompMatrix(&g_MagicView, &g_MagicSpearMatrix, &g_MagicSpearWork->matrix);
        matrix = &g_MagicSpearWork->matrix;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSpear, g_CurrentDb->ot, 12, g_BattlePrim);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSpearShine, &g_CurrentDb->ot[-16], 12, g_BattlePrim);
    BattleComputeRelativeMatrix(&g_MagicView, matrix, &g_MagicSpearWork->matrix);
    SetRotMatrix(&g_MagicSpearWork->matrix);
    SetTransMatrix(&g_MagicSpearWork->matrix);
    RotTrans(&g_MagicSpearEnds[0], &g_MagicSpearWork->scale, &g_MagicSpearWork->flag);
    g_MagicSpearTrail[g_MagicSpearTrailStep][0].vx = g_MagicSpearWork->scale.vx;
    g_MagicSpearTrail[g_MagicSpearTrailStep][0].vy = g_MagicSpearWork->scale.vy;
    g_MagicSpearTrail[g_MagicSpearTrailStep][0].vz = g_MagicSpearWork->scale.vz;
    RotTrans(&g_MagicSpearEnds[1], &g_MagicSpearWork->scale, &g_MagicSpearWork->flag);
    g_MagicSpearTrail[g_MagicSpearTrailStep][1].vx = g_MagicSpearWork->scale.vx;
    g_MagicSpearTrail[g_MagicSpearTrailStep][1].vy = g_MagicSpearWork->scale.vy;
    g_MagicSpearTrail[g_MagicSpearTrailStep][1].vz = g_MagicSpearWork->scale.vz;
    g_MagicSpearTrailStep ^= 1;
    if (g_MagicSpearHasTrail) {
        SetRotMatrix(&g_MagicView);
        SetTransMatrix(&g_MagicView);
        poly = g_BattlePrim;
        g_MagicSpearWork->depth =
            RotAverage4(&g_MagicSpearTrail[g_MagicSpearTrailStep][0], &g_MagicSpearTrail[g_MagicSpearTrailStep][1],
                        &g_MagicSpearTrail[g_MagicSpearTrailStep ^ 1][0],
                        &g_MagicSpearTrail[g_MagicSpearTrailStep ^ 1][1], (s32*)&poly->x0, (s32*)&poly->x1,
                        (s32*)&poly->x2, (s32*)&poly->x3, &g_MagicSpearWork->p, &g_MagicSpearWork->flag);
        if (!(g_MagicSpearWork->flag & GTE_CLIP_FLAGS)) {
            setlen(poly, 8);
            PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) = G4_CODE_TRANS;
            PRIM_WORD(poly->r2) = PRIM_WORD(poly->r3) = G4_CODE_TRANS | 0x400080;
            AddPrim(&g_CurrentDb->ot[g_MagicSpearWork->depth >> 2], poly);
            g_BattlePrim = poly + 1;
        }
    }
    g_MagicSpearHasTrail = 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

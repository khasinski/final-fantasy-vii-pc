//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include <inline_o.h>

s32 g_MagicRayAngle;
extern SVECTOR g_MagicRayPoints[3];

typedef struct {
    MATRIX matrix;
    s32 depth;
    s32 interpolation;
    s32 flag;
    DVECTOR screen;
    s32 offsetX;
    s32 offsetY;
} RayWork;

#define RAY_WORK ((RayWork*)PSX_SCRATCHPAD(0x000))

// A thin triangle, bright at its tip in the middle, that opens and closes again and turns all the while.
void MagicDrawRay(void) {
    MATRIX* matrix = &RAY_WORK->matrix;
    s32* depth = &RAY_WORK->depth;
    s32* interpolation = &RAY_WORK->interpolation;
    s32* flag = &RAY_WORK->flag;
    DVECTOR* screen = &RAY_WORK->screen;
    s32* offsetX = &RAY_WORK->offsetX;
    s32* offsetY = &RAY_WORK->offsetY;
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    POLY_G3* poly;
    s32 frame;
    s32 width;

    frame = effect->frame;
    if (frame < 5) {
        width = effect->scale * frame / 5;
    } else if ((frame -= 5) < 1) {
        width = effect->scale;
    } else if ((frame -= 1) < 5) {
        width = effect->scale + -effect->scale * frame / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicRayPoints[0].vx = -width;
    g_MagicRayPoints[1].vx = width;
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    *depth = RotTransPers(&effect->pos, (s32*)screen, interpolation, flag);
    ReadGeomOffset(offsetX, offsetY);
    RotMatrixYXZ(&effect->velocity, matrix);
    matrix->t[0] = (screen->vx - *offsetX) * 8;
    matrix->t[1] = (screen->vy - *offsetY) * 8;
    matrix->t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    poly = g_MagicPrimBuffer;
    gte_ldv3(&g_MagicRayPoints[0], &g_MagicRayPoints[1], &g_MagicRayPoints[2]);
    gte_rtpt();
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    gte_stdp(interpolation);
    gte_stflg(flag);
    gte_avsz3();
    gte_stotz(interpolation);
    if (!(*flag & GTE_CLIP_FLAGS)) {
        setlen(poly, 6);
        PRIM_WORD(poly->r0) = PRIM_WORD(poly->r1) = G3_CODE_TRANS | 0x1010;
        PRIM_WORD(poly->r2) = G3_CODE_TRANS | 0xFFFFFF;
        AddPrim(&g_CurrentDb->ot[*depth >> 2], poly);
        g_MagicPrimBuffer = poly + 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vz += effect->spin;
    }
}

// One ray a frame, at least a quarter of the circle from the last.
void MagicAddRays(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* ray;
    s32 rate;
    s32 turn;

    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(ONE_PIECE, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            ray->pos = effect->pos;
            ray->velocity.vx = 0;
            ray->velocity.vy = 0;
            turn = (rand() & 0x7FF) + 1024;
            ray->velocity.vz = g_MagicRayAngle = (turn + g_MagicRayAngle) & 0xFFF;
            ray->scale = rand() % 200 + 100;
            ray->spin = rand() % 48 + 16;
            if (rand() & 1) {
                ray->spin = -ray->spin;
            }
        }
        effect->frame++;
        if (effect->frame >= 54) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

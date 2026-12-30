//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

extern ModelRenderDesc g_MagicPillar;
extern s32 g_MagicPillarInside[];

// In the scratchpad
typedef struct {
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR scale;
    MATRIX view;
} MagicPillarWork;

#define PILLAR_WORK ((MagicPillarWork*)PSX_SCRATCHPAD(0x000))

// Two pillars of fire, one inside the other, that turn against each other. They grow, also while they fade.
void MagicDrawPillar(void) {
    MATRIX* matrix = &PILLAR_WORK->matrix;
    SVECTOR* rotation = &PILLAR_WORK->rotation;
    VECTOR* scale = &PILLAR_WORK->scale;
    MATRIX* view = &PILLAR_WORK->view;
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 angle; // in steps of 128
    s32 back;  // the same for the inner pillar, which turns the other way

    frame = effect->frame;
    if (frame < 20) {
        g_MagicPillar.color = 0;
        scale->vx = scale->vy = scale->vz = frame * 0x1000 / 20;
    } else if ((frame -= 20) < 0) { // never: the part of full size has no frames
        scale->vx = scale->vy = scale->vz = 0x1000;
        g_MagicPillar.color = 0;
    } else if (frame < 45) {
        scale->vx = scale->vy = scale->vz = frame * 0x800 / 45 + 0x1000;
        g_MagicPillar.color = frame * 0x1000 / 45;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    rotation->vx = 0;
    angle = effect->frame;
    rotation->vy = angle << 7;
    rotation->vz = 0;
    RotMatrixYXZ(rotation, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    SetFarColor(0, 0, 0);
    g_MagicPillar.model = g_MagicPillarOutside;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    back = effect->frame;
    rotation->vy = -(back << 7);
    RotMatrixYXZ(rotation, matrix);
    ScaleMatrix(matrix, scale);
    MulMatrix0(&g_MagicView, matrix, view);
    SetRotMatrix(view);
    g_MagicPillar.model = g_MagicPillarInside;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

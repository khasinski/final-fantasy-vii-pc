//! PSYQ=3.3 CC1=2.6.3
#include "beata.h"
#include "draw_model.h"

// A funnel of fire turns around the targets with a cap over it, while sparks fly around them.
#define WHIRL_FRAMES 50
#define WHIRL_FADE_FRAME 42

extern s32 g_MagicFunnelModel[];
extern s32 g_MagicCapModel[];

// Draws a part of the whirl in the matrix that is set, turns it and fades it out at the end.
static inline void DrawWhirl(MagicBetaEffect* effect, s32* model) {
    s16 level;

    level = 0x80;
    SET_MODEL_DESC(SCRATCH_MODEL, model, MODEL_SEMI_TRANS, level, BLEND_ADD, 0);
    if (effect->frame >= WHIRL_FADE_FRAME) {
        SCRATCH_MODEL->color = level - (effect->frame - WHIRL_FADE_FRAME) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= WHIRL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->frame++;
    }
}

// Stands on the ground, wide at the bottom, and narrows to a neck.
void MagicDrawFunnel(void) {
    MagicBetaEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s16 size;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    size = effect->size;
    scale.vy = scale.vz = size;
    scale.vz = scale.vx = size / 3 + size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DrawWhirl(effect, g_MagicFunnelModel);
}

// A shallow dome over the neck of the funnel, the same with another model.
void MagicDrawCap(void) {
    MagicBetaEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s16 size;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    size = effect->size;
    scale.vy = scale.vz = size;
    scale.vz = scale.vx = size / 3 + size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DrawWhirl(effect, g_MagicCapModel);
}

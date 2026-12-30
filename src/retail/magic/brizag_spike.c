//! PSYQ=3.3 CC1=2.6.3
#include "brizag_spike.h"
#include "draw_model.h"

// The spikes of ice of brizag and brizag2.
#define SPIKE_FADE_FRAMES 6

extern s32 g_MagicSpikeModel[];

// The spike points at the target and is still `offset` away from it.
#define PLACE_SPIKE()                                                                                                  \
    angles.vx = effect->angles[0];                                                                                     \
    angles.vy = effect->angles[1];                                                                                     \
    angles.vz = 0;                                                                                                     \
    RotMatrixYXZ(&angles, &matrix);                                                                                    \
    back.vx = 0;                                                                                                       \
    back.vy = -effect->offset;                                                                                         \
    back.vz = 0;                                                                                                       \
    ApplyMatrix(&matrix, &back, (VECTOR*)matrix.t);                                                                    \
    matrix.t[0] += effect->pos.vx;                                                                                     \
    matrix.t[1] += effect->pos.vy;                                                                                     \
    matrix.t[2] += effect->pos.vz;                                                                                     \
    scale.vx = scale.vy = scale.vz = effect->scale;                                                                    \
    ScaleMatrix(&matrix, &scale);                                                                                      \
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);                                                                \
    SetRotMatrix(&matrix);                                                                                             \
    SetTransMatrix(&matrix)

// Brings it closer until it touches.
#define PUSH_SPIKE()                                                                                                   \
    effect->offset -= effect->speed;                                                                                   \
    if (effect->offset < 0) {                                                                                          \
        effect->offset = 0;                                                                                            \
    }

// Pushed in from outside, and gone at once at its end.
void MagicDrawSpike(void) {
    SVECTOR angles;
    SVECTOR facing; // unused, like `turn`: left over, MagicDrawDisc in sailess.c moves its model by them
    SVECTOR back;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;

    PLACE_SPIKE();
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSpikeModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        PUSH_SPIKE();
        effect->frame++;
    }
}

// Fades for its last six frames.
void MagicDrawFadingSpike(void) {
    SVECTOR angles;
    SVECTOR facing; // unused, like `turn`: left over, MagicDrawDisc in sailess.c moves its model by them
    SVECTOR back;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;
    s16 level;

    PLACE_SPIKE();
    level = 0x80;
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSpikeModel, MODEL_SEMI_TRANS, level, BLEND_ADD, 0);
    if (effect->frame >= effect->duration) {
        SCRATCH_MODEL->color = level - (effect->frame - effect->duration) * 21;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->duration + SPIKE_FADE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        PUSH_SPIKE();
        effect->frame++;
    }
}

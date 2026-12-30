//! PSYQ=3.3 CC1=2.6.3
#include "spark_beam.h"

#ifndef BEAM_GROWTH
#define BEAM_GROWTH 8
#endif
#ifndef BEAM_FRAMES
#define BEAM_FRAMES 45
#endif
#define BEAM_FADE_FRAMES 8 // to come up; from BEAM_OUT_FRAME on it goes out, down to a level of 1
#define BEAM_OUT_FRAME (BEAM_FRAMES - 7)

extern s16 g_MagicBeamLevel;
extern VECTOR g_MagicBeamScale;
extern ModelRenderDesc g_MagicBeam;

// Turns about its axis and gets thicker.
void MagicDrawBeam(void) {
    MATRIX matrix;
    MATRIX view;
    MagicBeamEffect* effect = CURRENT_EFFECT;

    effect->velocity.vx = -effect->frame << 7;
    RotMatrixYXZ(&effect->velocity, &matrix);
    g_MagicBeamScale.vy = effect->length;
    g_MagicBeamScale.vx = g_MagicBeamScale.vz = (effect->growth + 0x100) * 26;
    ScaleMatrix(&matrix, &g_MagicBeamScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBeam.color = g_MagicBeamLevel << 4;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->growth += BEAM_GROWTH;
        if (effect->frame < BEAM_FADE_FRAMES) {
            g_MagicBeamLevel++;
        }
        if (effect->frame >= BEAM_OUT_FRAME) {
            g_MagicBeamLevel--;
        }
        if (++effect->frame == BEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "club2.h"
#include "draw_model.h"

// The ring a club bursts into: it widens and flattens.
void MagicDrawRing(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = effect->pitch;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->size;
    scale.vy = effect->growth;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRingModel, MODEL_NO_CULL | MODEL_SEMI_TRANS, 128 - effect->frame * 12,
                   BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 10) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pitch += effect->pitchSpin;
        effect->pitchSpin -= effect->pitchSpin >> 3;
        effect->size += effect->size >> 3;
        effect->growth -= effect->growth >> 3;
        effect->frame++;
    }
}

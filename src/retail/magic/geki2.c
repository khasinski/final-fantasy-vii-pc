//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

// Two layers of the same dome, one picture apart.
void MagicDrawDome(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    rotation.vy = rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    g_MagicDomeScale.vx = g_MagicDomeScale.vy = g_MagicDomeScale.vz = effect->frame * 0x280;
    ScaleMatrix(&matrix, &g_MagicDomeScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicDome.model = g_MagicDomeModels[effect->frame % 4];
    g_MagicDome.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicDome.color = (rcos(effect->frame * 68) * 128) >> 12;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDome, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicDome.model = g_MagicDomeModels[(effect->frame + 1) % 4];
    g_MagicDome.color = (rcos(effect->frame * 68) * 96) >> 12;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicDome, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawDust(void) {
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vy -= effect->velocity.vy / 4;
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame == g_MagicDustFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

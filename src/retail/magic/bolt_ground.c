//! PSYQ=3.3 CC1=2.6.3

#include "bolt.h"

#ifndef GROUND_GROWTH
#define GROUND_GROWTH 0x600
#endif

extern ModelRenderDesc g_MagicBoltGround;
extern MATRIX g_MagicBoltGroundMatrix;

// The light on the ground grows for sixteen frames and fades in the last eight.
void MagicDrawBoltGround(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;
    MATRIX m;
    s32 frame = effect->frame;
    s16 scale;

    if (frame < 8) {
        g_MagicBoltGround.color = 128;
    } else {
        frame -= 8;
        if (frame < 8) {
            g_MagicBoltGround.color = -(frame * 128) / 8 + 128;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    scale = effect->frame * GROUND_GROWTH;
    g_MagicBoltGroundMatrix.m[0][0] = g_MagicBoltGroundMatrix.m[2][1] = scale;
    g_MagicBoltGroundMatrix.m[1][2] = -scale;
    g_MagicBoltGroundMatrix.t[0] = effect->pos.vx;
    g_MagicBoltGroundMatrix.t[1] = effect->pos.vy;
    g_MagicBoltGroundMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicBoltGroundMatrix, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBoltGround, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

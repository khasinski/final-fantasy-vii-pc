//! PSYQ=3.3 CC1=2.6.3
#include "kien.h"

#define BURST_SCALE 0x1600

s32 g_MagicBurstFrameCount; // of its animation
SpriteRenderDesc g_MagicBurst;
extern MATRIX g_MagicBurstMatrix;
MATRIX g_MagicBurstTurn;

// For a sprite that is turned in the world and does not face the camera. Original bug: only the diagonal of the matrix
// is set, the rest is left from the last frame.
MATRIX* MagicSetTurnedMatrix(SVECTOR* pos, SVECTOR rotation, s16 scale) {
    VECTOR direction; // unused: left over, MagicSetTurnedMatrix in hari1000.c normalizes the place into it
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)g_MagicBurstMatrix.t, &flag);
    g_MagicBurstMatrix.m[0][0] = g_MagicBurstMatrix.m[1][1] = g_MagicBurstMatrix.m[2][2] = scale;
    MulMatrix(&g_MagicBurstMatrix, &g_BattleWorldView.m);
    RotMatrixYXZ(&rotation, &g_MagicBurstTurn);
    MulMatrix(&g_MagicBurstMatrix, &g_MagicBurstTurn);
    SetRotMatrix(&g_MagicBurstMatrix);
    SetTransMatrix(&g_MagicBurstMatrix);
    return &g_MagicBurstMatrix;
}

void MagicDrawBurst(void) {
    MagicBladeEffect* effect = CURRENT_EFFECT;

    MagicSetTurnedMatrix(&effect->pos, effect->velocity, BURST_SCALE);
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicBurstFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

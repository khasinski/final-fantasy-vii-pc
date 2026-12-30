//! PSYQ=3.3 CC1=2.6.3
#include "laser2.h"

#define MUZZLE_FRAMES 8

extern SpriteRenderDesc g_MagicMuzzle;
SpriteAnim g_MagicMuzzleFrames;

// The flash where the beams leave the caster.
void MagicDrawMuzzle(void) {
    MATRIX matrix;
    VECTOR scale = {0x1800, 0x1800, 0x1800};
    Laser2BeamEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&effect->velocity, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicMuzzle.frameIndex = effect->frame % g_MagicMuzzleFrames.frameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == MUZZLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

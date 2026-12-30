//! PSYQ=3.3 CC1=2.6.3
#include "mgbeam.h"

extern SpriteRenderDesc g_MagicMuzzle;
s32 g_MagicMuzzleFrames;
extern SVECTOR g_MagicMuzzleAngles;
extern VECTOR g_MagicMuzzleScale;

// The flash where the beam leaves the caster, turned to the target.
void MagicDrawMuzzle(void) {
    MATRIX matrix;
    MagicBeamEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicMuzzleAngles, &matrix);
    MulMatrix0(&g_MagicHeading, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicMuzzleScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicMuzzle.frameIndex = effect->frame % g_MagicMuzzleFrames;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMuzzle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

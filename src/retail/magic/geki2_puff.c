//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

extern SpriteRenderDesc g_MagicPuff;
SVECTOR g_MagicPuffOffset;
SVECTOR g_MagicPuffPos;

// A puff of dust that turns about its centre, slower and slower. Its slot holds the rotation as the velocity,
// the turn per frame as the angle and the distance from the centre as the speed.
void MagicDrawPuff(void) {
    MATRIX matrix;
    s32 flag;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    g_MagicPuffOffset.vy = effect->speed;
    RotMatrixYXZ(&effect->velocity, &matrix);
    SetRotMatrix(&matrix);
    // A mistake of the original: the position is loaded here, but set only below.
    SetTransMatrix(&matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    RotTransSV(&g_MagicPuffOffset, &g_MagicPuffPos, &flag);
    BattleSetBillboardMatrix(&g_MagicPuffPos, 0x1200, 0);
    g_MagicPuff.frameIndex = effect->frame >> 1;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vx += effect->angle;
        effect->angle -= effect->angle / 4;
        if (++effect->frame == g_MagicDustFrameCount * 2) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "tsurara.h"

#define FLAKE_FRAMES 20

extern SpriteRenderDesc g_MagicFlake;
extern SpriteAnim* g_MagicFlakeFrames[];
MATRIX g_MagicFlakeMatrix;

// The scale has no effect: RotMatrixYXZ sets the whole rotation part anew.
MATRIX* MagicSetFlakeMatrix(SVECTOR* pos, SVECTOR* rotation, s16 scale) {
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        g_MagicFlakeMatrix.m[0][i] = g_MagicFlakeMatrix.m[1][i] = g_MagicFlakeMatrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(pos, (VECTOR*)g_MagicFlakeMatrix.t, &flag);
    g_MagicFlakeMatrix.m[0][0] = g_MagicFlakeMatrix.m[1][1] = g_MagicFlakeMatrix.m[2][2] = scale;
    RotMatrixYXZ(rotation, &g_MagicFlakeMatrix);
    SetRotMatrix(&g_MagicFlakeMatrix);
    SetTransMatrix(&g_MagicFlakeMatrix);
    return &g_MagicFlakeMatrix;
}

// A snowflake is thrown up, falls and gets darker.
void MagicDrawFlake(void) {
    MagicTsuraraEffect* effect = CURRENT_DETACHED;
    SVECTOR rotation;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->frame << 8;
    MagicSetFlakeMatrix(&effect->pos, &rotation, 0x1800);
    g_MagicFlake.frames = g_MagicFlakeFrames[effect->picture];
    g_MagicFlake.color.r = g_MagicFlake.color.g = g_MagicFlake.color.b =
        effect->frame >= FLAKE_FRAMES - 8 ? (FLAKE_FRAMES - effect->frame) << 4 : 0x80;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlake, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->velocity.vy += 40;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == FLAKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

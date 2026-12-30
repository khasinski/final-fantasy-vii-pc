//! PSYQ=3.3 CC1=2.6.3
#ifdef RING_DETACHED
#include "saikyo.h"

typedef MagicWaveEffect MagicRingEffect;

#define CURRENT_RING CURRENT_DETACHED
#define RING_PRIM g_BattlePrim
#else
#include "jammer.h"

typedef MagicJammerEffect MagicRingEffect;

#define CURRENT_RING CURRENT_EFFECT
#define RING_PRIM g_MagicPrimBuffer
#endif

extern SpriteRenderDesc g_MagicRing;
extern SpriteAnim* g_MagicRingFrames[RING_KINDS];

// Turns while it flies and gets darker in its last seven frames.
void MagicDrawRing(void) {
    MATRIX matrix;
    MATRIX turn;
    SVECTOR rotation;
    s32 flag;
    MagicRingEffect* effect = CURRENT_RING;
    s16 level;
    s16 i;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->frame << 8;
    for (i = 0; i < 3; i++) {
        matrix.m[i][0] = matrix.m[i][1] = matrix.m[i][2] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x1400;
    RotMatrixYXZ(&rotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    level = effect->frame >= RING_FRAMES - 8 ? RING_FRAMES - effect->frame : 8;
    g_MagicRing.frames = g_MagicRingFrames[effect->kind];
    g_MagicRing.color.r = g_MagicRing.color.g = g_MagicRing.color.b = level << 4;
    RING_PRIM = BattleSpriteAnimAdd(&g_MagicRing, g_CurrentDb->ot, 12, RING_PRIM);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "tail.h"

extern SpriteRenderDesc g_MagicSpike;

// A flat spike that shoots out from the place of a hit or an explosion, turned the way it flies. Its animation stands
// still: nothing sets the frameIndex.
void MagicDrawSpike(void) {
    MATRIX rotation;
    MATRIX transform;
    SVECTOR angles;
    s32 flag;
    s16 i;
    MagicTailEffect* effect = CURRENT_DETACHED;

    for (i = 0; i < 3; i++) {
        transform.m[0][i] = transform.m[1][i] = transform.m[2][i] = 0;
    }
    angles.vz = effect->roll + 0x400;
    angles.vx = 0;
    angles.vy = effect->type;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)transform.t, &flag);
    transform.m[0][0] = transform.m[1][1] = transform.m[2][2] = 0x6000;
    MulMatrix(&transform, &g_BattleWorldView.m);
    RotMatrixYXZ(&angles, &rotation);
    MulMatrix(&transform, &rotation);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    g_MagicSpike.color.r = g_MagicSpike.color.g = g_MagicSpike.color.b = 0x80 - effect->frame * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSpike, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == SPIKE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR angles;
#ifdef BOLT_HAS_ROLL
    s16 roll; // tbreath has the same type for its shards, which roll; a bolt does not use it
#endif
    s16 type;
#ifdef BOLT_HAS_ROLL
    s16 pad18[4];
#else
    s16 pad16[5];
#endif
} HOST_SLOT MagicBoltEffect;

extern MagicBoltEffect g_BattleDetachedSlots[];
extern SpriteRenderDesc g_MagicBolt;
extern SpriteAnim* g_MagicBoltAnims[2];

// A bolt that the flash of triangle or the ball of tbreath throws off: a sprite that stays in its place, turned on the
// screen by its own angles.
void MagicDrawBolt(void) {
    MATRIX rotation;
    MATRIX transform;
    SVECTOR angles; // unused: the angles come from the effect
    s32 flag;
    s16 i;
    MagicBoltEffect* effect = CURRENT_DETACHED;

    for (i = 0; i < 3; i++) {
        transform.m[0][i] = transform.m[1][i] = transform.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)transform.t, &flag);
    transform.m[0][0] = transform.m[1][1] = transform.m[2][2] = 0x3000;
    RotMatrixYXZ(&effect->angles, &rotation);
    MulMatrix(&transform, &rotation);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    g_MagicBolt.frameIndex = effect->frame;
    g_MagicBolt.frames = g_MagicBoltAnims[effect->type];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBolt, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == g_MagicBoltAnims[effect->type]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

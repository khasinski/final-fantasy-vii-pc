//! PSYQ=3.3 CC1=2.6.3
#ifdef PUFF_OF_STONE
#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[3];
    s16 kind;
    s16 pad1C[2];
} HOST_SLOT MagicJammerEffect;

extern MagicJammerEffect g_BattleEffectSlots[];
#else
#include "jammer.h"
#endif

extern SpriteRenderDesc g_MagicPuff;
extern SpriteAnim* g_MagicPuffAnims[];

#ifndef PUFF_DEPTH
#define PUFF_DEPTH 0
#endif

// A glint, a puff (jammer2) or a burst (daionpa) drifts until its animation ends.
void MagicDrawPuff(void) {
    MagicJammerEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, PUFF_DEPTH);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPuff.frames = g_MagicPuffAnims[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame == g_MagicPuffAnims[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

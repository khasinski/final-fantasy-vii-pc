//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"

#ifndef IMPACT_SCALE
#define IMPACT_SCALE 0x2000
#endif

// An overlay can have up to three of these with an animation of their own: the names differ, and one goes into the
// buffer of the battle.
#ifdef IMPACT_BATTLE_BUFFER
#define IMPACT_BUFFER g_BattlePrim
#define MagicDrawImpact MagicDrawBattleImpact
#define g_MagicImpact g_MagicBattleImpact
#define g_MagicImpactFrameCount g_MagicBattleImpactFrameCount
#else
#define IMPACT_BUFFER g_MagicPrimBuffer
#ifdef IMPACT_EXACT_END
#define MagicDrawImpact MagicDrawImpactExact
#define g_MagicImpact g_MagicImpactExact
#define g_MagicImpactFrameCount g_MagicImpactExactFrameCount
#endif
#endif

#ifdef IMPACT_DETACHED
extern EffectPosSlot g_BattleDetachedSlots[];
#else
extern EffectPosSlot g_BattleEffectSlots[];
#endif
extern SpriteRenderDesc g_MagicImpact;
s32 g_MagicImpactFrameCount; // of its animation

// An animation at one place, once from its first picture to the last: mostly a hit, in some overlays a spark, dust or a
// flash.
void MagicDrawImpact(void) {
#ifdef IMPACT_DETACHED
    EffectPosSlot* effect = CURRENT_DETACHED;
#else
    EffectPosSlot* effect = CURRENT_EFFECT;
#endif

    BattleSetBillboardMatrix(&effect->pos, IMPACT_SCALE, 0);
    g_MagicImpact.frameIndex = effect->frame;
    IMPACT_BUFFER = BattleSpriteAnimAdd(&g_MagicImpact, g_CurrentDb->ot, 12, IMPACT_BUFFER);
    if (!g_BattlePaused) {
        effect->frame++;
#ifdef IMPACT_EXACT_END
        if (effect->frame == g_MagicImpactFrameCount) {
#else
        if (effect->frame >= g_MagicImpactFrameCount) {
#endif
            effect->startFrame = EFFECT_DONE;
        }
    }
}

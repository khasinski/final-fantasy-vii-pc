//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

#ifndef SEQUENCE_SCALE
#define SEQUENCE_SCALE 0x2000
#endif
#ifndef SEQUENCE_INDEX
#define SEQUENCE_INDEX 0x16
#endif

// SEQUENCE_INDEX is the offset of the index, for which the effects use different fields.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    u8 pad0C[SEQUENCE_INDEX - 12];
    s16 index; // of the animation
    u8 tail[30 - SEQUENCE_INDEX];
} HOST_SLOT MagicSequenceEffect;

#ifdef SEQUENCE_DETACHED
extern MagicSequenceEffect g_BattleDetachedSlots[];
#else
extern MagicSequenceEffect g_BattleEffectSlots[];
#endif
#ifdef SEQUENCE_LOCAL
#define SEQUENCE_BUFFER g_MagicPrimBuffer
#else
#define SEQUENCE_BUFFER g_BattlePrim
#endif
extern SpriteRenderDesc g_MagicSequence;
extern SpriteAnim* g_MagicAnimations[];

// Plays one of the animations of g_MagicAnimations at a place.
void MagicDrawSequence(void) {
#ifdef SEQUENCE_DETACHED
    MagicSequenceEffect* effect = CURRENT_DETACHED;
#else
    MagicSequenceEffect* effect = CURRENT_EFFECT;
#endif

#ifdef SEQUENCE_FIRST_SCALE
    BattleSetBillboardMatrix(&effect->pos, effect->index == 0 ? SEQUENCE_FIRST_SCALE : SEQUENCE_SCALE, 0);
#else
    BattleSetBillboardMatrix(&effect->pos, SEQUENCE_SCALE, 0);
#endif
#ifdef SEQUENCE_SELECT_FIRST
    g_MagicSequence.frames = g_MagicAnimations[effect->index];
    g_MagicSequence.frameIndex = effect->frame;
#else
    g_MagicSequence.frameIndex = effect->frame;
    g_MagicSequence.frames = g_MagicAnimations[effect->index];
#endif
    SEQUENCE_BUFFER = BattleSpriteAnimAdd(&g_MagicSequence, g_CurrentDb->ot, 12, SEQUENCE_BUFFER);
    if (!g_BattlePaused) {
        effect->frame++;
#ifdef SEQUENCE_EXACT_END
        if (effect->frame == g_MagicAnimations[effect->index]->frameCount) {
#else
        if (effect->frame >= g_MagicAnimations[effect->index]->frameCount) {
#endif
            effect->startFrame = EFFECT_DONE;
        }
    }
}

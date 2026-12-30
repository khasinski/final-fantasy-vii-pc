//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

#ifndef DRIFT_SCALE
#define DRIFT_SCALE 0x4000
#endif

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    u8 pad[12];
} HOST_SLOT MagicDriftEffect;

#ifdef DRIFT_ATTACHED
extern MagicDriftEffect g_BattleEffectSlots[];
#define DRIFT_BUFFER g_MagicPrimBuffer
#else
#define DRIFT_BUFFER g_BattlePrim
extern MagicDriftEffect g_BattleDetachedSlots[];
#endif
extern SpriteRenderDesc g_MagicDrift;
extern SpriteAnim g_MagicDriftFrames;

// A spark that drifts off until its animation ends.
void MagicDrawDrift(void) {
#ifdef DRIFT_ATTACHED
    MagicDriftEffect* effect = CURRENT_EFFECT;
#else
    MagicDriftEffect* effect = CURRENT_DETACHED;
#endif

    BattleSetBillboardMatrix(&effect->pos, DRIFT_SCALE, 0);
    g_MagicDrift.frameIndex = effect->frame;
    DRIFT_BUFFER = BattleSpriteAnimAdd(&g_MagicDrift, g_CurrentDb->ot, 12, DRIFT_BUFFER);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >= g_MagicDriftFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

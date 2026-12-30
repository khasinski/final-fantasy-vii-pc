//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 from;
    s16 to;
    s16 frames;
    s16 pad[11];
} HOST_SLOT MagicZoomEffect;

extern MagicZoomEffect g_BattleEffectSlots[];

// Moves the projection distance of the camera from one value to another; the last frame is a step short of it.
void MagicUpdateZoom(void) {
    MagicZoomEffect* effect = CURRENT_EFFECT;
    s32 progress = (effect->frame << 12) / effect->frames;

    g_BattleProjection = effect->from + (((effect->to - effect->from) * progress) >> 12);
    if (!g_BattlePaused && ++effect->frame >= effect->frames) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStartZoom(s32 from, s32 to, s32 frames) {
    MagicZoomEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateZoom)];

    effect->from = from;
    effect->to = to;
    effect->frames = frames;
}

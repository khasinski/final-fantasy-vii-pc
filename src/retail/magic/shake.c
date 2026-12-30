//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "summon_camera.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 strength;
    s16 rise;
    s16 hold;
    s16 fall;
    u8 pad[20];
} HOST_SLOT MagicShakeEffect;

extern MagicShakeEffect g_BattleEffectSlots[];

#ifndef SHAKE_AXIS
#define SHAKE_AXIS vy
#endif

// Shakes the view: the offset changes its sign in every frame, grows to `strength`, stays and goes back to 0. `rise`,
// `hold` and `fall` are the frames for that.
void MagicShakeView(void) {
    MagicShakeEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 t;
    s32 offset;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < effect->rise) {
            t = (frame << 12) / effect->rise;
            offset = (effect->strength * t) >> 12;
        } else if ((frame -= effect->rise) < effect->hold) {
            offset = effect->strength;
        } else if ((frame -= effect->hold) >= effect->fall) {
            effect->startFrame = EFFECT_DONE;
            g_BattleWorldView.u.trans.SHAKE_AXIS = 0;
            return;
        } else {
            t = (frame << 12) / effect->fall;
            offset = (effect->strength * (FP12_ONE - t)) >> 12;
        }
        g_BattleWorldView.u.trans.SHAKE_AXIS = effect->frame & 1 ? offset : -offset;
        effect->frame++;
    }
}

void MagicSpawnShake(s32 strength, s32 rise, s32 hold, s32 fall) {
    MagicShakeEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicShakeView)];

    effect->strength = strength;
    effect->rise = rise;
    effect->hold = hold;
    effect->fall = fall;
}

//! PSYQ=3.3 CC1=2.6.3

#include "eruption.h"

#ifndef ERUPTION_FRAMES
#define ERUPTION_FRAMES 70
#endif
#ifndef ERUPTION_FLASH_STEP
#define ERUPTION_FLASH_STEP 4
#endif
#define FLASH_FRAMES 16 // to come. To go it takes one less, so the level ends a step above 0

// Starts the eruption and hits the target, or all of them, once the last particles are up. Some variants tint the
// screen and shake the camera.
void MagicUpdatePath(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
#ifdef ERUPTION_ALL
    s16 i;
#endif

#ifdef ERUPTION_FLASH
    g_BattlePrim = BattleAddScreenFlash(ERUPTION_FLASH(g_MagicFlashLevel));
#endif
    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleEffectRegister(MagicDrawEruption);
        }
#ifdef ERUPTION_FLASH
        if (effect->frame < FLASH_FRAMES) {
            g_MagicFlashLevel += ERUPTION_FLASH_STEP;
        }
        if (effect->frame > ERUPTION_FRAMES - FLASH_FRAMES) {
            g_MagicFlashLevel -= ERUPTION_FLASH_STEP;
        }
#endif
        if (effect->frame == SPURT_FRAMES) {
#ifdef ERUPTION_ALL
            HIT_TARGETS();
#else
            BattleQueueTargetImpact(effect->target);
#endif
        }
#ifdef ERUPTION_SHAKE
        g_BattleCameraTarget.vy += ERUPTION_SHAKE - effect->frame % 2 * (ERUPTION_SHAKE * 2);
#endif
        if (++effect->frame == ERUPTION_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

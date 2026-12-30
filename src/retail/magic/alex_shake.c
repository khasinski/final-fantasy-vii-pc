//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"

#define UP_DOWN_FRAMES 40
#define TO_FRO_FRAMES 30
#define FADE_FRAMES 10
#define SHAKE_SIZE 50

s32 g_MagicShakeY;
s32 g_MagicShakeZ;

// Shakes the camera up and down, then to and fro, then up and down until it fades away.
void MagicShakeCamera(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    g_MagicShakeZ = 0;
    g_MagicShakeY = 0;
    if (frame < UP_DOWN_FRAMES) {
        g_MagicShakeY = SHAKE_SIZE;
    } else {
        frame -= UP_DOWN_FRAMES;
        if (frame < TO_FRO_FRAMES) {
            g_MagicShakeZ = SHAKE_SIZE;
        } else {
            frame -= TO_FRO_FRAMES;
            if (frame < FADE_FRAMES) {
                g_MagicShakeY = ((FP12_ONE - (frame << 12) / FADE_FRAMES) * SHAKE_SIZE) >> 12;
            } else {
                effect->state = EFFECT_DONE;
                return;
            }
        }
    }
    if (effect->frame & 1) {
        g_BattleCameraPos.vy += g_MagicShakeY;
        g_BattleCameraTarget.vy += g_MagicShakeY;
        g_BattleCameraPos.vz += g_MagicShakeZ;
        g_BattleCameraTarget.vz += g_MagicShakeZ;
    } else {
        g_BattleCameraPos.vy -= g_MagicShakeY;
        g_BattleCameraTarget.vy -= g_MagicShakeY;
        g_BattleCameraPos.vz -= g_MagicShakeZ;
        g_BattleCameraTarget.vz -= g_MagicShakeZ;
    }
    effect->frame++;
}

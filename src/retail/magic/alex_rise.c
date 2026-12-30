//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"

#define FADE_FRAMES 30
#define SHAKE_FRAMES 10
#define RISE_FRAMES (FADE_FRAMES + SHAKE_FRAMES)
#define SETTLE_FRAMES 5
#define TOP_HEIGHT 1000

// Alexander rises out of the ground from 20000 below it to 1000 above, and sinks back to it. On the way he grows to
// his size and his colours appear; in the last frames before the top he shakes harder and harder.
void MagicRaiseAlexander(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 t;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame >= FADE_FRAMES && effect->frame < RISE_FRAMES) {
            frame = effect->frame - FADE_FRAMES;
            t = (frame << 12) / SHAKE_FRAMES;
            if (effect->frame & 1) {
                g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_MagicPlace.t[2] + ((t * 1000) >> 12);
            } else {
                g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_MagicPlace.t[2] - ((t * 1000) >> 12);
            }
        } else {
            g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_MagicPlace.t[2];
        }
        if (effect->frame < FADE_FRAMES) {
            t = ((effect->frame + 1) << 12) / FADE_FRAMES;
            t = 0x1000 - t;
            for (i = 0; i < 2; i++) {
                t = rsin(t / 4);
            }
            t = 0x1000 - t;
            g_BattleModels[EFFECT_MODEL_SLOT].scale = ((t * 0x800) >> 12) + 0x800;
            g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = 0x1000 - t;
        }
        frame = effect->frame;
        if (frame < RISE_FRAMES) {
            t = ((frame + 1) << 12) / RISE_FRAMES;
            t = 0x1000 - t;
            for (i = 0; i < 2; i++) {
                t = rsin(t / 4);
            }
            t = 0x1000 - t;
            g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy =
                (-(t * (ALEX_START_DEPTH + TOP_HEIGHT)) >> 12) + ALEX_START_DEPTH;
        } else {
            frame -= RISE_FRAMES;
            if (frame < SETTLE_FRAMES) {
                g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy += TOP_HEIGHT / SETTLE_FRAMES;
            } else {
                effect->state = EFFECT_DONE;
                return;
            }
        }
        effect->frame++;
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 height; // of the shaking, and so the state of the effect
    s16 frame;
    s16 pad4[9];
    s16 decay;
    s16 pad18[4];
} HOST_SLOT TitanShakeEffect;

extern TitanShakeEffect g_BattleEffectSlots[];
extern TitanShakeEffect* g_MagicShakeEffect;

// Moves the camera up and down in turn, by "decay" less each time.
void MagicShakeView(void) {
    TitanShakeEffect* effect = CURRENT_EFFECT;

    if (effect->height != EFFECT_DONE) {
        if (effect->frame & 1) {
            g_BattleCameraPos.vy += effect->height;
            g_BattleCameraTarget.vy += effect->height;
        } else {
            g_BattleCameraPos.vy -= effect->height;
            g_BattleCameraTarget.vy -= effect->height;
        }
        if (!g_BattlePaused) {
            effect->height -= effect->decay;
            if (effect->height < 0) {
                effect->height = 0;
            }
            effect->frame++;
        }
    }
}

// Starts or changes the shaking; a height of 0 ends it.
void MagicSetShake(s32 height, s32 decay) {
    if (height != 0) {
        if (g_MagicShakeEffect == NULL) {
            g_MagicShakeEffect = &g_BattleEffectSlots[BattleEffectRegister(MagicShakeView)];
        }
        g_MagicShakeEffect->height = height;
        g_MagicShakeEffect->decay = decay;
    } else if (g_MagicShakeEffect != NULL) {
        g_MagicShakeEffect->height = EFFECT_DONE;
        g_MagicShakeEffect = NULL;
    }
}

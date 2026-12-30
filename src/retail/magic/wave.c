//! PSYQ=3.3 CC1=2.6.3

#include "wave.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[7];
    s16 index; // of the animation, see sequence_water.c
    s16 pad1C[2];
} HOST_SLOT MagicSplashEffect; // the wave itself uses only the first two

extern MagicSplashEffect g_BattleEffectSlots[];

// Darkens the stage while the wave crosses it, then splashes every target on frames 37 to 43 and hits them on 40.
void MagicUpdateWave(void) {
    MagicSplashEffect* effect = CURRENT_EFFECT;
    MagicSplashEffect* splash;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
            BattleStartStageFade(4096, 4);
        }
        if (effect->frame == 20) {
            BattleStartStageFade(0, 8);
        }
        if (effect->frame == 0) {
            BattleEffectRegister(MagicDrawWave);
        }
        if (effect->frame >= 37 && effect->frame < 44) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    splash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &splash->pos);
                    splash->pos.vx += rand() % 600 - 300;
                    splash->pos.vy += rand() % 600 - 300;
                    splash->pos.vz += rand() % 600 - 300;
                    splash->index = 1;
                    splash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &splash->pos);
                    splash->pos.vx += rand() % 1400 - 700;
                    splash->pos.vy += rand() % 1400 - 700;
                    splash->pos.vz += rand() % 1400 - 700;
                    splash->index = 0;
                }
            }
        }
        if (effect->frame == 40) {
            HIT_TARGETS();
        }
        if (++effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

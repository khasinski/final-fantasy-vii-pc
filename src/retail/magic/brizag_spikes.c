//! PSYQ=3.3 CC1=2.6.3
#include "brizag_spike.h"
#include "brizag_rounds.h"

#ifndef SPIKES_ONLY
#include "brizag.h"
#endif

#define FLASH_FRAME 24

// Six rounds of six spikes. Those of the last three stay until the flash. In brizag the ice follows; brizag2, which
// includes this file with SPIKES_ONLY, draws its ice elsewhere.
void MagicSpawnSpikes(void) {
    MagicIceEffect* effect;
    MagicIceEffect* child;
    s32 step;
    s32 size;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    step = effect->step;
    if (step < SPIKE_ROUNDS && effect->frame == g_MagicRoundFrames[step]) {
        size = effect->scale;
        if (size > 1000) {
            size = 1000;
        }
        scale = (size << 12) / 1250;
        for (i = 0; i < SPIKES_PER_ROUND; i++) {
            if (step < 3) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFadingSpike)];
                child->offset = rand() % 2000 + 4000;
                child->duration = g_MagicRoundLengths[step] + (child->offset & 3);
                child->speed = child->offset / child->duration;
            } else {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpike)];
                child->offset = rand() % 2000 + 4000;
                child->speed = child->offset / (g_MagicRoundLengths[step] + (child->offset & 3));
                child->duration = FLASH_FRAME - g_MagicRoundFrames[step];
            }
            child->pos = effect->pos;
            child->angles[0] = g_MagicSpikePitches[i] + g_MagicRoundPitches[step];
            child->angles[1] = g_MagicSpikeYaws[i] + g_MagicRoundYaws[step];
            child->scale = scale;
        }
        effect->step = ++step;
    }
    if (effect->frame == FLASH_FRAME) {
        BattleScreenFlashIn(1);
    } else if (effect->frame == 26) {
        BattleScreenFlashOut(4);
#ifndef SPIKES_ONLY
        child =
            &g_BattleEffectSlots[BattleEffectRegister(effect->duration ? MagicDrawBurstingIce : MagicDrawRisingIce)];
        child->pos = effect->pos;
        child->scale = (effect->scale << 12) / 1000;
#endif
        effect->startFrame = EFFECT_DONE;
    }
#ifndef SPIKES_ONLY
    if (effect->duration == 0) {
        if (effect->frame < STAGE_FADE_FRAMES) {
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
            g_BattleStageTint.level = effect->frame * 204;
        } else {
            g_BattleStageTint.level = 0x800;
        }
    }
#endif
    effect->frame++;
}

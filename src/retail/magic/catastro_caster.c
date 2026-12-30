//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"

#define JUMP_HEIGHT 10000
#define WHITEN_FRAMES 4

// The caster jumps out of the picture, waits there and falls back at the end.
void MagicMoveCaster(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (!g_BattlePaused) {
        frame = effect->frame + 1;
        if (frame < PHASE_DRAW) {
            // drawing phase
        } else if ((frame -= PHASE_DRAW) < PHASE_JUMP) {
            if (frame == 0) {
                BattleEffectRegister(MagicAddSparkles);
            }
            g_BattleModels[g_MagicCaster].rootTrans.vy = frame * frame * 100 - frame * 2000;
        } else if ((frame -= PHASE_JUMP) < PHASE_WAIT) {
            // wait phase
        } else if ((frame -= PHASE_WAIT) < PHASE_BEAM) {
            if (frame == 49) {
                g_BattleActorStates[g_MagicCaster].flags |= ACTOR_FROZEN;
            } else if (frame == PHASE_BEAM - 1) {
                g_BattleActorStates[g_MagicCaster].flags &= ~ACTOR_FROZEN;
            }
        } else if ((frame -= PHASE_BEAM) < PHASE_LAND) {
            g_BattleModels[g_MagicCaster].rootTrans.vy = frame * frame * 100 - JUMP_HEIGHT;
        } else {
            BattleEffectRegister(MagicAddSparkles);
            g_BattleModels[g_MagicCaster].rootTrans.vy = 0;
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame++;
    }
}

// Whitens the whole screen, and gives the stage its light back while nothing can be seen.
void MagicFadeStage(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleScreenFlashIn(WHITEN_FRAMES);
        }
        if (effect->frame == WHITEN_FRAMES) {
            g_BattleStageTint.level = 0;
        }
        if (effect->frame == WHITEN_FRAMES + 1) {
            BattleScreenFlashOut(5);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
